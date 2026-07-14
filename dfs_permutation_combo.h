#pragma once

#include <vector>
#include <algorithm>
#include <numeric>

namespace algo_combo {

// ============ 全排列（去重） ============
// 返回所有不重复的全排列
inline std::vector<std::vector<int>> permuteUnique(std::vector<int> nums) {
    std::sort(nums.begin(), nums.end());
    std::vector<std::vector<int>> result;
    do {
        result.push_back(nums);
    } while (std::next_permutation(nums.begin(), nums.end()));
    return result;
}

// ============ 组合 C(n, k) 枚举 ============
// 返回从 [0, n) 中选 k 个的所有组合
inline std::vector<std::vector<int>> combinations(int n, int k) {
    std::vector<std::vector<int>> result;
    std::vector<int> cur(k);
    std::function<void(int, int)> dfs = [&](int start, int depth) {
        if (depth == k) {
            result.push_back(cur);
            return;
        }
        for (int i = start; i <= n - (k - depth); ++i) {
            cur[depth] = i;
            dfs(i + 1, depth + 1);
        }
    };
    dfs(0, 0);
    return result;
}

// ============ next_permutation 封装 ============
// 原地下一个排列，返回是否成功（false 表示已是最后一个排列）
inline bool nextPermutation(std::vector<int>& nums) {
    return std::next_permutation(nums.begin(), nums.end());
}

} // namespace algo_combo
