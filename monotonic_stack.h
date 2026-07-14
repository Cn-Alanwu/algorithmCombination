#pragma once

#include <vector>
#include <stack>
#include <algorithm>

namespace algo_combo {

// ============ 下一个更大元素 ============
// 返回每个元素右侧第一个比它大的元素的下标，不存在则为 -1
inline std::vector<int> nextGreaterElement(const std::vector<int>& nums) {
    int n = (int)nums.size();
    std::vector<int> res(n, -1);
    std::stack<int> st;
    for (int i = 0; i < n; ++i) {
        while (!st.empty() && nums[st.top()] < nums[i]) {
            res[st.top()] = i;
            st.pop();
        }
        st.push(i);
    }
    return res;
}

// ============ 下一个更小元素 ============
inline std::vector<int> nextSmallerElement(const std::vector<int>& nums) {
    int n = (int)nums.size();
    std::vector<int> res(n, -1);
    std::stack<int> st;
    for (int i = 0; i < n; ++i) {
        while (!st.empty() && nums[st.top()] > nums[i]) {
            res[st.top()] = i;
            st.pop();
        }
        st.push(i);
    }
    return res;
}

// ============ 柱状图中最大矩形面积 ============
inline int largestRectangleArea(const std::vector<int>& heights) {
    std::stack<int> st;
    int n = (int)heights.size(), ans = 0;
    for (int i = 0; i <= n; ++i) {
        int h = (i == n) ? 0 : heights[i];
        while (!st.empty() && heights[st.top()] > h) {
            int height = heights[st.top()]; st.pop();
            int width = st.empty() ? i : i - st.top() - 1;
            ans = std::max(ans, height * width);
        }
        st.push(i);
    }
    return ans;
}

} // namespace algo_combo
