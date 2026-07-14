#pragma once

#include <vector>
#include <bitset>
#include <climits>
#include <algorithm>

namespace algo_combo {

// ============ Floyd-Warshall 全源最短路 ============
inline std::vector<std::vector<long long>> floydWarshall(int n,
    const std::vector<std::vector<long long>>& adj_matrix,
    long long INF = LLONG_MAX / 2)
{
    auto dist = adj_matrix;
    for (int k = 0; k < n; ++k)
        for (int i = 0; i < n; ++i)
            if (dist[i][k] != INF)
                for (int j = 0; j < n; ++j)
                    if (dist[k][j] != INF)
                        dist[i][j] = std::min(dist[i][j], dist[i][k] + dist[k][j]);
    return dist;
}

// ============ 传递闭包（Bitset 优化） ============
// 返回可达性矩阵 reach[i][j] == 1 表示 i 可达 j
inline std::vector<std::bitset<512>> transitiveClosure(int n, const std::vector<std::bitset<512>>& adj) {
    auto reach = adj;
    for (int k = 0; k < n; ++k)
        for (int i = 0; i < n; ++i)
            if (reach[i][k])
                reach[i] |= reach[k];
    return reach;
}

// ============ 最小环 ============
inline long long minCycle(int n, const std::vector<std::vector<long long>>& adj_matrix,
                          long long INF = LLONG_MAX / 2) {
    auto dist = adj_matrix;
    long long ans = INF;
    for (int k = 0; k < n; ++k) {
        for (int i = 0; i < k; ++i)
            for (int j = i + 1; j < k; ++j)
                if (dist[i][j] != INF && adj_matrix[i][k] != INF && adj_matrix[k][j] != INF)
                    ans = std::min(ans, dist[i][j] + adj_matrix[i][k] + adj_matrix[k][j]);
        for (int i = 0; i < n; ++i)
            if (dist[i][k] != INF)
                for (int j = 0; j < n; ++j)
                    if (dist[k][j] != INF)
                        dist[i][j] = std::min(dist[i][j], dist[i][k] + dist[k][j]);
    }
    return ans;
}

} // namespace algo_combo
