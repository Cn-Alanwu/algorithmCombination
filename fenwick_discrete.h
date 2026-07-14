#pragma once

#include <vector>
#include <algorithm>
#include <unordered_map>

namespace algo_combo {

// ============ 树状数组 (Fenwick Tree) ============
class FenwickTree {
    std::vector<long long> tree;
    int n;
public:
    FenwickTree(int size) : n(size), tree(size + 2, 0) {}
    // 单点加值，1-indexed
    void add(int idx, long long delta) {
        for (; idx <= n; idx += idx & -idx)
            tree[idx] += delta;
    }
    // 前缀和 [1, idx]
    long long prefix(int idx) const {
        long long sum = 0;
        for (; idx > 0; idx -= idx & -idx)
            sum += tree[idx];
        return sum;
    }
    // 区间和 [l, r]，1-indexed
    long long rangeSum(int l, int r) const {
        return prefix(r) - prefix(l - 1);
    }
};

// ============ 离散化工具 ============
// 将数组值映射到 [0, m) 的排名
template<typename T>
inline std::vector<int> discretize(const std::vector<T>& arr) {
    std::vector<T> sorted = arr;
    std::sort(sorted.begin(), sorted.end());
    sorted.erase(std::unique(sorted.begin(), sorted.end()), sorted.end());
    std::unordered_map<T, int> rank;
    for (int i = 0; i < (int)sorted.size(); ++i)
        rank[sorted[i]] = i;
    std::vector<int> result(arr.size());
    for (size_t i = 0; i < arr.size(); ++i)
        result[i] = rank[arr[i]];
    return result;
}

// ============ 逆序对计数 ============
inline long long countInversions(const std::vector<int>& arr) {
    auto disc = discretize(arr);
    int mx = *std::max_element(disc.begin(), disc.end()) + 1;
    FenwickTree ft(mx);
    long long ans = 0;
    for (int i = (int)disc.size() - 1; i >= 0; --i) {
        ans += ft.prefix(disc[i]);
        ft.add(disc[i] + 1, 1);
    }
    return ans;
}

} // namespace algo_combo
