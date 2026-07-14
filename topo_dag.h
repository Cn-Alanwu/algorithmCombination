#pragma once

#include <vector>
#include <queue>
#include <climits>
#include <algorithm>
#include <functional>

namespace algo_combo {

// ============ 拓扑排序 (Kahn) ============
// 返回拓扑序；若存在环则返回空
inline std::vector<int> topoSort(int n, const std::vector<std::vector<int>>& adj) {
    std::vector<int> indeg(n, 0);
    for (int u = 0; u < n; ++u)
        for (int v : adj[u])
            ++indeg[v];
    std::queue<int> q;
    for (int i = 0; i < n; ++i)
        if (indeg[i] == 0) q.push(i);
    std::vector<int> order;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        order.push_back(u);
        for (int v : adj[u])
            if (--indeg[v] == 0) q.push(v);
    }
    if ((int)order.size() < n) return {}; // 有环
    return order;
}

// ============ DAG 最长路 ============
inline std::vector<int> dagLongestPath(int n, const std::vector<std::vector<int>>& adj,
                                        const std::vector<int>& weight) {
    auto order = topoSort(n, adj);
    if (order.empty()) return {};
    std::vector<int> dist(n, INT_MIN);
    for (int u : order) {
        if (dist[u] == INT_MIN) dist[u] = weight[u];
        for (int v : adj[u])
            dist[v] = std::max(dist[v], dist[u] + weight[v]);
    }
    return dist;
}

// ============ 判断 DAG 是否有环 ============
inline bool hasCycle(int n, const std::vector<std::vector<int>>& adj) {
    return topoSort(n, adj).empty();
}

} // namespace algo_combo
