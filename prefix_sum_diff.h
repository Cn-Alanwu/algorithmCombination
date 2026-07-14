#pragma once

#include <vector>
#include <algorithm>

namespace algo_combo {

// ============ 一维前缀和 ============
class PrefixSum1D {
    std::vector<long long> pre;
public:
    PrefixSum1D(const std::vector<long long>& arr) {
        pre.resize(arr.size() + 1, 0);
        for (size_t i = 0; i < arr.size(); ++i)
            pre[i + 1] = pre[i] + arr[i];
    }
    // 查询 [l, r] 闭区间和，0-indexed
    long long query(int l, int r) const {
        return pre[r + 1] - pre[l];
    }
};

// ============ 二维前缀和 ============
class PrefixSum2D {
    std::vector<std::vector<long long>> pre;
public:
    PrefixSum2D(const std::vector<std::vector<long long>>& mat) {
        int m = (int)mat.size(), n = (int)mat[0].size();
        pre.assign(m + 1, std::vector<long long>(n + 1, 0));
        for (int i = 0; i < m; ++i)
            for (int j = 0; j < n; ++j)
                pre[i + 1][j + 1] = pre[i][j + 1] + pre[i + 1][j] - pre[i][j] + mat[i][j];
    }
    // 查询左上角 (r1,c1) 到右下角 (r2,c2) 闭区间和，0-indexed
    long long query(int r1, int c1, int r2, int c2) const {
        return pre[r2 + 1][c2 + 1] - pre[r1][c2 + 1] - pre[r2 + 1][c1] + pre[r1][c1];
    }
};

// ============ 一维差分数组 ============
class DiffArray1D {
    std::vector<long long> diff;
    int n;
public:
    DiffArray1D(int size) : n(size), diff(size + 2, 0) {}
    // 区间 [l, r] 加上 val，0-indexed
    void rangeAdd(int l, int r, long long val) {
        diff[l] += val;
        diff[r + 1] -= val;
    }
    // 还原最终数组
    std::vector<long long> restore() {
        std::vector<long long> result(n);
        long long cur = 0;
        for (int i = 0; i < n; ++i) {
            cur += diff[i];
            result[i] = cur;
        }
        return result;
    }
};

} // namespace algo_combo
