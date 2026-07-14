#pragma once

#include <vector>
#include <algorithm>
#include <climits>

namespace algo_combo {

// ============ 01 背包 ============
// 返回容量 W 下的最大价值
inline int knapsack01(int W, const std::vector<int>& weights, const std::vector<int>& values) {
    std::vector<int> dp(W + 1, 0);
    int n = (int)weights.size();
    for (int i = 0; i < n; ++i)
        for (int w = W; w >= weights[i]; --w)
            dp[w] = std::max(dp[w], dp[w - weights[i]] + values[i]);
    return dp[W];
}

// ============ 完全背包 ============
inline int knapsackComplete(int W, const std::vector<int>& weights, const std::vector<int>& values) {
    std::vector<int> dp(W + 1, 0);
    int n = (int)weights.size();
    for (int i = 0; i < n; ++i)
        for (int w = weights[i]; w <= W; ++w)
            dp[w] = std::max(dp[w], dp[w - weights[i]] + values[i]);
    return dp[W];
}

// ============ 多重背包（二进制拆分优化） ============
inline int knapsackMultiple(int W, const std::vector<int>& weights,
                            const std::vector<int>& values, const std::vector<int>& counts) {
    std::vector<int> dp(W + 1, 0);
    int n = (int)weights.size();
    for (int i = 0; i < n; ++i) {
        int k = 1, remain = counts[i];
        while (remain > 0) {
            int take = std::min(k, remain);
            int w = weights[i] * take, v = values[i] * take;
            for (int j = W; j >= w; --j)
                dp[j] = std::max(dp[j], dp[j - w] + v);
            remain -= take;
            k <<= 1;
        }
    }
    return dp[W];
}

// ============ 分组背包 ============
inline int knapsackGroup(int W,
    const std::vector<std::vector<int>>& group_weights,
    const std::vector<std::vector<int>>& group_values) {
    std::vector<int> dp(W + 1, 0);
    int g = (int)group_weights.size();
    for (int i = 0; i < g; ++i) {
        for (int w = W; w >= 0; --w) {
            int sz = (int)group_weights[i].size();
            for (int k = 0; k < sz; ++k) {
                if (w >= group_weights[i][k])
                    dp[w] = std::max(dp[w], dp[w - group_weights[i][k]] + group_values[i][k]);
            }
        }
    }
    return dp[W];
}

} // namespace algo_combo
