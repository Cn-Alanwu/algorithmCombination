#pragma once

#include <vector>
#include <algorithm>
#include <numeric>
#include <tuple>

namespace algo_combo {

// ============ 并查集（路径压缩 + 按秩合并） ============
class DSU {
    std::vector<int> parent, rank;
public:
    DSU(int n) : parent(n), rank(n, 0) {
        std::iota(parent.begin(), parent.end(), 0);
    }
    int find(int x) {
        return parent[x] == x ? x : parent[x] = find(parent[x]);
    }
    bool unite(int x, int y) {
        x = find(x), y = find(y);
        if (x == y) return false;
        if (rank[x] < rank[y]) std::swap(x, y);
        parent[y] = x;
        if (rank[x] == rank[y]) ++rank[x];
        return true;
    }
    bool same(int x, int y) { return find(x) == find(y); }
};

// ============ Kruskal 最小生成树 ============
// 返回 {MST总权重, 选中的边列表(每条边为 {u, v, w})}
inline std::pair<long long, std::vector<std::tuple<int, int, long long>>>
kruskalMST(int n, const std::vector<std::tuple<int, int, long long>>& edges) {
    auto sorted = edges;
    std::sort(sorted.begin(), sorted.end(),
              [](auto& a, auto& b) { return std::get<2>(a) < std::get<2>(b); });
    DSU dsu(n);
    long long total = 0;
    std::vector<std::tuple<int, int, long long>> mst;
    for (auto& [u, v, w] : sorted) {
        if (dsu.unite(u, v)) {
            total += w;
            mst.push_back({u, v, w});
        }
    }
    return {total, mst};
}

// ============ 判断连通性 ============
inline bool isConnected(int n, const std::vector<std::pair<int, int>>& edges) {
    DSU dsu(n);
    for (auto& [u, v] : edges) dsu.unite(u, v);
    int root = dsu.find(0);
    for (int i = 1; i < n; ++i)
        if (dsu.find(i) != root) return false;
    return true;
}

} // namespace algo_combo
