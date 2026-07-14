#pragma once

#include <vector>
#include <algorithm>

namespace algo_combo {

class Tarjan {
public:
    int n, timer;
    std::vector<std::vector<int>> g;
    std::vector<int> dfn, low;
    std::vector<bool> inStack;

    // SCC results
    std::vector<int> compId;
    std::vector<std::vector<int>> dag;
    int sccCnt;
    std::vector<int> stk;

    // Articulation / Bridge results
    std::vector<int> articulation;
    std::vector<std::pair<int,int>> bridges;

    // BCC Vertex results
    std::vector<std::vector<int>> bccVertex;
    // BCC Edge results
    std::vector<int> bccEdgeId;
    int bccECnt;
    std::vector<std::pair<int,int>> edgeStack;

    Tarjan(int _n) : n(_n), timer(0), g(n + 1), dfn(n + 1, 0), low(n + 1),
                     inStack(n + 1, false), compId(n + 1), sccCnt(0), bccEdgeId(0), bccECnt(0) {}

    void addEdge(int u, int v) { g[u].push_back(v); }

    // --- SCC ---
    void findSCC() {
        timer = sccCnt = 0;
        for (int i = 1; i <= n; ++i) if (!dfn[i]) dfsSCC(i);
    }

    void dfsSCC(int u) {
        dfn[u] = low[u] = ++timer;
        stk.push_back(u); inStack[u] = true;
        for (int v : g[u]) {
            if (!dfn[v]) { dfsSCC(v); low[u] = std::min(low[u], low[v]); }
            else if (inStack[v]) low[u] = std::min(low[u], dfn[v]);
        }
        if (dfn[u] == low[u]) {
            ++sccCnt;
            while (true) {
                int w = stk.back(); stk.pop_back();
                inStack[w] = false; compId[w] = sccCnt;
                if (w == u) break;
            }
        }
    }

    std::vector<std::vector<int>> buildDAG() {
        dag.resize(sccCnt + 1);
        for (int u = 1; u <= n; ++u)
            for (int v : g[u])
                if (compId[u] != compId[v])
                    dag[compId[u]].push_back(compId[v]);
        for (int i = 1; i <= sccCnt; ++i) {
            std::sort(dag[i].begin(), dag[i].end());
            dag[i].erase(std::unique(dag[i].begin(), dag[i].end()), dag[i].end());
        }
        return dag;
    }

    // --- Articulation & Bridges (undirected) ---
    void findCutAndBridge() {
        timer = 0;
        for (int i = 1; i <= n; ++i) if (!dfn[i]) dfsAB(i, 0);
    }

    void dfsAB(int u, int par) {
        dfn[u] = low[u] = ++timer;
        int child = 0;
        for (int v : g[u]) {
            if (v == par) continue;
            if (!dfn[v]) {
                ++child; dfsAB(v, u);
                low[u] = std::min(low[u], low[v]);
                if (low[v] >= dfn[u] && par) articulation.push_back(u);
                if (low[v] > dfn[u]) bridges.push_back({u, v});
            } else low[u] = std::min(low[u], dfn[v]);
        }
        if (!par && child > 1) articulation.push_back(u);
    }

    // --- BCC Vertex ---
    void findBCCVertex() {
        timer = 0; bccVertex.clear();
        for (int i = 1; i <= n; ++i) if (!dfn[i]) {
            dfn.assign(n + 1, 0); low.assign(n + 1, 0);
            timer = 0; stk.clear();
            dfsBCCV(i, 0);
            if (!stk.empty()) bccVertex.push_back(stk);
        }
    }

    void dfsBCCV(int u, int par) {
        dfn[u] = low[u] = ++timer; stk.push_back(u);
        for (int v : g[u]) {
            if (v == par) continue;
            if (!dfn[v]) {
                dfsBCCV(v, u);
                low[u] = std::min(low[u], low[v]);
                if (low[v] >= dfn[u]) {
                    std::vector<int> comp;
                    while (true) { int w = stk.back(); stk.pop_back(); comp.push_back(w); if (w == v) break; }
                    comp.push_back(u);
                    bccVertex.push_back(comp);
                }
            } else low[u] = std::min(low[u], dfn[v]);
        }
    }

    // --- BCC Edge ---
    void findBCCEdge() {
        timer = bccECnt = 0; edgeStack.clear();
        bccEdgeId.assign(n + 1, 0);
        for (int i = 1; i <= n; ++i) if (!dfn[i]) {
            dfn.assign(n + 1, 0); low.assign(n + 1, 0);
            timer = 0; dfsBCCE(i, 0);
        }
    }

    void dfsBCCE(int u, int par) {
        dfn[u] = low[u] = ++timer;
        for (int v : g[u]) {
            if (v == par) continue;
            if (!dfn[v]) {
                edgeStack.push_back({u, v});
                dfsBCCE(v, u);
                low[u] = std::min(low[u], low[v]);
                if (low[v] >= dfn[u]) {
                    ++bccECnt;
                    while (true) {
                        auto e = edgeStack.back(); edgeStack.pop_back();
                        bccEdgeId[e.first] = bccEdgeId[e.second] = bccECnt;
                        if (e.first == u && e.second == v) break;
                    }
                }
            } else if (dfn[v] < dfn[u]) {
                edgeStack.push_back({u, v});
                low[u] = std::min(low[u], dfn[v]);
            }
        }
    }
};

} // namespace algo_combo
