#pragma once

#include <vector>
#include <algorithm>

namespace algo_combo {

template <typename T>
class HeavyLightDecomp {
public:
    int n;
    std::vector<std::vector<int>> g;
    std::vector<T> val;
    std::vector<int> sz, fa, depth, heavy, top, dfn, rnk;
    std::vector<T> bit;
    int timer;

    HeavyLightDecomp(int _n, const std::vector<T>& _val)
        : n(_n), g(n + 1), val(_val), sz(n + 1), fa(n + 1), depth(n + 1),
          heavy(n + 1, 0), top(n + 1), dfn(n + 1), rnk(n + 1), bit(n + 2, 0), timer(0) {}

    void addEdge(int u, int v) { g[u].push_back(v); g[v].push_back(u); }

    void build(int root = 1) {
        dfs1(root, 0);
        dfs2(root, root);
        for (int i = 1; i <= n; ++i) trAdd(dfn[i], val[i]);
    }

    void dfs1(int u, int par) {
        sz[u] = 1; fa[u] = par; depth[u] = depth[par] + 1;
        int mx = 0;
        for (int v : g[u]) if (v != par) {
            dfs1(v, u);
            sz[u] += sz[v];
            if (sz[v] > mx) { mx = sz[v]; heavy[u] = v; }
        }
    }

    void dfs2(int u, int tp) {
        top[u] = tp; dfn[u] = ++timer; rnk[timer] = u;
        if (heavy[u]) dfs2(heavy[u], tp);
        for (int v : g[u]) if (v != fa[u] && v != heavy[u]) dfs2(v, v);
    }

    int lca(int u, int v) {
        while (top[u] != top[v]) {
            if (depth[top[u]] < depth[top[v]]) std::swap(u, v);
            u = fa[top[u]];
        }
        return depth[u] < depth[v] ? u : v;
    }

    T pathQuery(int u, int v) {
        T res = 0;
        while (top[u] != top[v]) {
            if (depth[top[u]] < depth[top[v]]) std::swap(u, v);
            res += trSum(dfn[top[u]], dfn[u]);
            u = fa[top[u]];
        }
        if (depth[u] > depth[v]) std::swap(u, v);
        res += trSum(dfn[u], dfn[v]);
        return res;
    }

    void pathUpdate(int u, int v, T x) {
        while (top[u] != top[v]) {
            if (depth[top[u]] < depth[top[v]]) std::swap(u, v);
            trRangeAdd(dfn[top[u]], dfn[u], x);
            u = fa[top[u]];
        }
        if (depth[u] > depth[v]) std::swap(u, v);
        trRangeAdd(dfn[u], dfn[v], x);
    }

    T subtreeQuery(int u) { return trSum(dfn[u], dfn[u] + sz[u] - 1); }

    void subtreeUpdate(int u, T x) { trRangeAdd(dfn[u], dfn[u] + sz[u] - 1, x); }

private:
    void trAdd(int idx, T x) { for (; idx <= n; idx += idx & -idx) bit[idx] += x; }

    T trSum(int idx) { T s = 0; for (; idx; idx -= idx & -idx) s += bit[idx]; return s; }
    T trSum(int l, int r) { return trSum(r) - trSum(l - 1); }

    void trRangeAdd(int l, int r, T x) { trAdd(l, x); trAdd(r + 1, -x); }
};

} // namespace algo_combo
