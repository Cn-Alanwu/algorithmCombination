#pragma once

#include <vector>
#include <queue>
#include <climits>
#include <algorithm>
#include <functional>

namespace algo_combo {

// ============ Dijkstra 堆优化 ============
// 返回 {最短距离数组, 前驱数组（用于路径还原）}
inline std::pair<std::vector<long long>, std::vector<int>>
dijkstra(int n, const std::vector<std::vector<std::pair<int, long long>>>& adj, int start) {
    std::vector<long long> dist(n, LLONG_MAX);
    std::vector<int> prev(n, -1);
    using State = std::pair<long long, int>;
    std::priority_queue<State, std::vector<State>, std::greater<State>> pq;
    dist[start] = 0;
    pq.push({0, start});
    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d != dist[u]) continue;
        for (auto& [v, w] : adj[u]) {
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                prev[v] = u;
                pq.push({dist[v], v});
            }
        }
    }
    return {dist, prev};
}

// ============ 路径还原 ============
inline std::vector<int> getPath(const std::vector<int>& prev, int target) {
    std::vector<int> path;
    for (int v = target; v != -1; v = prev[v])
        path.push_back(v);
    std::reverse(path.begin(), path.end());
    return path;
}

// ============ 次短路 ============
inline long long secondShortest(int n, const std::vector<std::vector<std::pair<int, long long>>>& adj,
                                int start, int target) {
    std::vector<long long> dist1(n, LLONG_MAX), dist2(n, LLONG_MAX);
    using State = std::pair<long long, int>;
    std::priority_queue<State, std::vector<State>, std::greater<State>> pq;
    dist1[start] = 0;
    pq.push({0, start});
    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d > dist2[u]) continue;
        for (auto& [v, w] : adj[u]) {
            long long nd = d + w;
            if (nd < dist1[v]) {
                dist2[v] = dist1[v];
                dist1[v] = nd;
                pq.push({nd, v});
            } else if (nd > dist1[v] && nd < dist2[v]) {
                dist2[v] = nd;
                pq.push({nd, v});
            }
        }
    }
    return dist2[target];
}

} // namespace algo_combo
