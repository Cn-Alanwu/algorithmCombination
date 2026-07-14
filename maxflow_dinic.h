#pragma once

#include <vector>
#include <queue>
#include <cstring>
#include <algorithm>

namespace algo_combo {

class Dinic {
public:
    struct Edge {
        int to, rev;
        long long cap;
    };

    int n;
    std::vector<std::vector<Edge>> g;
    std::vector<int> level, iter;

    Dinic(int _n) : n(_n), g(_n), level(_n), iter(_n) {}

    void addEdge(int u, int v, long long cap) {
        g[u].push_back({v, (int)g[v].size(), cap});
        g[v].push_back({u, (int)g[u].size() - 1, 0});
    }

    bool bfs(int s, int t) {
        std::fill(level.begin(), level.end(), -1);
        std::queue<int> q;
        level[s] = 0; q.push(s);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (auto& e : g[u]) {
                if (e.cap > 0 && level[e.to] < 0) {
                    level[e.to] = level[u] + 1;
                    q.push(e.to);
                }
            }
        }
        return level[t] >= 0;
    }

    long long dfs(int u, int t, long long f) {
        if (u == t) return f;
        for (int& i = iter[u]; i < (int)g[u].size(); ++i) {
            Edge& e = g[u][i];
            if (e.cap > 0 && level[u] < level[e.to]) {
                long long d = dfs(e.to, t, std::min(f, e.cap));
                if (d > 0) {
                    e.cap -= d;
                    g[e.to][e.rev].cap += d;
                    return d;
                }
            }
        }
        return 0;
    }

    long long maxFlow(int s, int t) {
        long long flow = 0;
        while (bfs(s, t)) {
            std::fill(iter.begin(), iter.end(), 0);
            long long f;
            while ((f = dfs(s, t, 1LL << 60)) > 0) flow += f;
        }
        return flow;
    }

    std::vector<bool> minCut(int s) {
        std::vector<bool> vis(n, false);
        std::queue<int> q;
        vis[s] = true; q.push(s);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (auto& e : g[u]) if (e.cap > 0 && !vis[e.to]) { vis[e.to] = true; q.push(e.to); }
        }
        return vis;
    }

    // Bipartite matching: left 0..L-1, right 0..R-1, source=L+R, sink=L+R+1
    static std::pair<int, std::vector<std::pair<int,int>>>
    bipartiteMatch(int L, int R, const std::vector<std::pair<int,int>>& edges) {
        Dinic d(L + R + 2);
        int S = L + R, T = S + 1;
        for (int i = 0; i < L; ++i) d.addEdge(S, i, 1);
        for (int j = 0; j < R; ++j) d.addEdge(L + j, T, 1);
        for (auto& e : edges) d.addEdge(e.first, L + e.second, 1);
        int match = (int)d.maxFlow(S, T);

        std::vector<std::pair<int,int>> scheme;
        for (int u = 0; u < L; ++u)
            for (auto& e : d.g[u])
                if (e.to >= L && e.to < L + R && e.cap == 0)
                    scheme.push_back({u, e.to - L});
        return {match, scheme};
    }
};

} // namespace algo_combo
