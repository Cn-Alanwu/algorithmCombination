#pragma once

#include <functional>
#include <vector>
#include <algorithm>

namespace algo_combo {

// ============ 二分答案：最大化最小值 ============
// f(mid) 返回 true 表示 mid 可行，false 表示不可行
// 返回满足条件的最大的 mid
template<typename T = long long>
inline T binarySearchMaxMin(T lo, T hi, const std::function<bool(T)>& check) {
    while (lo < hi) {
        T mid = lo + (hi - lo + 1) / 2;
        if (check(mid))
            lo = mid;
        else
            hi = mid - 1;
    }
    return lo;
}

// ============ 二分答案：最小化最大值 ============
// f(mid) 返回 true 表示 mid 可行，false 表示不可行
// 返回满足条件的最小的 mid
template<typename T = long long>
inline T binarySearchMinMax(T lo, T hi, const std::function<bool(T)>& check) {
    while (lo < hi) {
        T mid = lo + (hi - lo) / 2;
        if (check(mid))
            hi = mid;
        else
            lo = mid + 1;
    }
    return lo;
}

} // namespace algo_combo
