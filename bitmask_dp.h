#pragma once

#include <vector>
#include <algorithm>
#include <climits>

namespace algo_combo {

// Traveling Salesman Problem: shortest Hamiltonian cycle
// dist: n x n matrix; returns min cost; INF if impossible
long long tsp(const std::vector<std::vector<long long>>& dist) {
    int n = (int)dist.size();
    int total = 1 << n;
    std::vector<std::vector<long long>> dp(total, std::vector<long long>(n, LLONG_MAX / 2));
    dp[1][0] = 0;
    for (int mask = 1; mask < total; ++mask)
        for (int u = 0; u < n; ++u) if (mask & (1 << u) && dp[mask][u] < LLONG_MAX / 2)
            for (int v = 0; v < n; ++v) if (!(mask & (1 << v)) && dist[u][v] < LLONG_MAX / 2)
                dp[mask | (1 << v)][v] = std::min(dp[mask | (1 << v)][v], dp[mask][u] + dist[u][v]);
    long long ans = LLONG_MAX / 2;
    for (int i = 0; i < n; ++i)
        if (dist[i][0] < LLONG_MAX / 2)
            ans = std::min(ans, dp[total - 1][i] + dist[i][0]);
    return ans;
}

// Min-cost set cover: cost per element, each subset is a bitmask
// costs: cost[i] for subset-i; total = 1<<M; returns min cost to cover all, INF if impossible
long long minSetCover(int M, const std::vector<long long>& costs, const std::vector<int>& masks) {
    int total = 1 << M;
    std::vector<long long> dp(total, LLONG_MAX / 2);
    dp[0] = 0;
    int K = (int)masks.size();
    for (int i = 0; i < K; ++i)
        for (int mask = total - 1; mask >= 0; --mask)
            dp[mask | masks[i]] = std::min(dp[mask | masks[i]], dp[mask] + costs[i]);
    return dp[total - 1];
}

// Enumerate all subsets of a mask (excluding empty and full)
// callback(submask, mask)
template <typename F>
void subsetEnum(int mask, F callback) {
    for (int sub = (mask - 1) & mask; sub; sub = (sub - 1) & mask)
        callback(sub, mask);
}

} // namespace algo_combo
