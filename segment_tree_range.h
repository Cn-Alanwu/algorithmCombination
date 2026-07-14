#pragma once

#include <vector>
#include <algorithm>
#include <climits>
#include <functional>

namespace algo_combo {

template<typename T = long long>
class SegTree {
private:
    int n;
    std::vector<T> tree, lazy_add, lazy_mul;
    std::vector<T> tree_max, tree_min;
    std::vector<bool> has_max, has_min;

    void apply_add(int idx, T val) {
        tree[idx] += val;
        lazy_add[idx] += val;
        if (has_max[idx]) tree_max[idx] += val;
        if (has_min[idx]) tree_min[idx] += val;
    }
    void apply_mul(int idx, T val) {
        tree[idx] *= val;
        lazy_mul[idx] *= val;
        lazy_add[idx] *= val;
        if (has_max[idx]) tree_max[idx] *= val;
        if (has_min[idx]) tree_min[idx] *= val;
    }
    void push(int idx, int l, int r) {
        if (lazy_mul[idx] != 1) {
            apply_mul(idx * 2, lazy_mul[idx]);
            apply_mul(idx * 2 + 1, lazy_mul[idx]);
            lazy_mul[idx] = 1;
        }
        if (lazy_add[idx] != 0) {
            apply_add(idx * 2, lazy_add[idx]);
            apply_add(idx * 2 + 1, lazy_add[idx]);
            lazy_add[idx] = 0;
        }
    }
    void pull(int idx) {
        tree[idx] = tree[idx * 2] + tree[idx * 2 + 1];
        if (has_max[idx * 2] && has_max[idx * 2 + 1]) {
            tree_max[idx] = std::max(tree_max[idx * 2], tree_max[idx * 2 + 1]);
            has_max[idx] = true;
        } else if (has_max[idx * 2]) {
            tree_max[idx] = tree_max[idx * 2]; has_max[idx] = true;
        } else if (has_max[idx * 2 + 1]) {
            tree_max[idx] = tree_max[idx * 2 + 1]; has_max[idx] = true;
        }
        if (has_min[idx * 2] && has_min[idx * 2 + 1]) {
            tree_min[idx] = std::min(tree_min[idx * 2], tree_min[idx * 2 + 1]);
            has_min[idx] = true;
        } else if (has_min[idx * 2]) {
            tree_min[idx] = tree_min[idx * 2]; has_min[idx] = true;
        } else if (has_min[idx * 2 + 1]) {
            tree_min[idx] = tree_min[idx * 2 + 1]; has_min[idx] = true;
        }
    }
    void range_add(int idx, int l, int r, int ql, int qr, T val) {
        if (ql <= l && r <= qr) { apply_add(idx, val); return; }
        push(idx, l, r);
        int mid = (l + r) / 2;
        if (ql <= mid) range_add(idx * 2, l, mid, ql, qr, val);
        if (qr > mid)  range_add(idx * 2 + 1, mid + 1, r, ql, qr, val);
        pull(idx);
    }
    void range_mul(int idx, int l, int r, int ql, int qr, T val) {
        if (ql <= l && r <= qr) { apply_mul(idx, val); return; }
        push(idx, l, r);
        int mid = (l + r) / 2;
        if (ql <= mid) range_mul(idx * 2, l, mid, ql, qr, val);
        if (qr > mid)  range_mul(idx * 2 + 1, mid + 1, r, ql, qr, val);
        pull(idx);
    }
    T range_sum(int idx, int l, int r, int ql, int qr) {
        if (ql <= l && r <= qr) return tree[idx];
        push(idx, l, r);
        int mid = (l + r) / 2;
        T res = 0;
        if (ql <= mid) res += range_sum(idx * 2, l, mid, ql, qr);
        if (qr > mid)  res += range_sum(idx * 2 + 1, mid + 1, r, ql, qr);
        return res;
    }
    T range_max(int idx, int l, int r, int ql, int qr) {
        if (ql <= l && r <= qr) return tree_max[idx];
        push(idx, l, r);
        int mid = (l + r) / 2;
        T res = LLONG_MIN;
        if (ql <= mid) res = std::max(res, range_max(idx * 2, l, mid, ql, qr));
        if (qr > mid)  res = std::max(res, range_max(idx * 2 + 1, mid + 1, r, ql, qr));
        return res;
    }
    T range_min(int idx, int l, int r, int ql, int qr) {
        if (ql <= l && r <= qr) return tree_min[idx];
        push(idx, l, r);
        int mid = (l + r) / 2;
        T res = LLONG_MAX;
        if (ql <= mid) res = std::min(res, range_min(idx * 2, l, mid, ql, qr));
        if (qr > mid)  res = std::min(res, range_min(idx * 2 + 1, mid + 1, r, ql, qr));
        return res;
    }
    void build(int idx, int l, int r, const std::vector<T>& arr, bool need_maxmin) {
        if (l == r) {
            tree[idx] = arr[l];
            if (need_maxmin) { tree_max[idx] = tree_min[idx] = arr[l]; has_max[idx] = has_min[idx] = true; }
            return;
        }
        int mid = (l + r) / 2;
        build(idx * 2, l, mid, arr, need_maxmin);
        build(idx * 2 + 1, mid + 1, r, arr, need_maxmin);
        pull(idx);
    }

public:
    // 用数组初始化，size 为数组大小，need_maxmin 是否需要最值
    SegTree(int size, bool need_maxmin = false) {
        n = size;
        int sz = 4 * n + 5;
        tree.assign(sz, 0);
        lazy_add.assign(sz, 0);
        lazy_mul.assign(sz, 1);
        if (need_maxmin) {
            tree_max.assign(sz, 0);
            tree_min.assign(sz, 0);
            has_max.assign(sz, false);
            has_min.assign(sz, false);
        }
    }
    void build(const std::vector<T>& arr, bool need_maxmin = false) {
        n = (int)arr.size() - 1; // 1-indexed
        int sz = 4 * n + 5;
        tree.assign(sz, 0);
        lazy_add.assign(sz, 0);
        lazy_mul.assign(sz, 1);
        if (need_maxmin) {
            tree_max.assign(sz, 0);
            tree_min.assign(sz, 0);
            has_max.assign(sz, false);
            has_min.assign(sz, false);
        }
        build(1, 1, n, arr, need_maxmin);
    }
    void rangeAdd(int l, int r, T val) { range_add(1, 1, n, l, r, val); }
    void rangeMul(int l, int r, T val) { range_mul(1, 1, n, l, r, val); }
    T rangeSum(int l, int r) { return range_sum(1, 1, n, l, r); }
    T rangeMax(int l, int r) { return range_max(1, 1, n, l, r); }
    T rangeMin(int l, int r) { return range_min(1, 1, n, l, r); }
};

} // namespace algo_combo
