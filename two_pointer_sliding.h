#pragma once

#include <string>
#include <vector>
#include <unordered_map>
#include <deque>
#include <climits>
#include <algorithm>

namespace algo_combo {

// ============ 最长无重复字符子串 ============
inline int lengthOfLongestSubstring(const std::string& s) {
    std::unordered_map<char, int> last;
    int l = 0, ans = 0;
    for (int r = 0; r < (int)s.size(); ++r) {
        if (last.count(s[r]) && last[s[r]] >= l)
            l = last[s[r]] + 1;
        last[s[r]] = r;
        ans = std::max(ans, r - l + 1);
    }
    return ans;
}

// ============ 最小覆盖子串 ============
inline std::string minWindow(const std::string& s, const std::string& t) {
    std::unordered_map<char, int> need, window;
    for (char c : t) need[c]++;
    int l = 0, r = 0, formed = 0, required = (int)need.size();
    int minLen = INT_MAX, start = 0;
    while (r < (int)s.size()) {
        char c = s[r++];
        if (need.count(c)) {
            window[c]++;
            if (window[c] == need[c]) formed++;
        }
        while (formed == required) {
            if (r - l < minLen) {
                minLen = r - l;
                start = l;
            }
            char d = s[l++];
            if (need.count(d)) {
                if (window[d] == need[d]) formed--;
                window[d]--;
            }
        }
    }
    return minLen == INT_MAX ? "" : s.substr(start, minLen);
}

// ============ 定长滑动窗口最大值（单调队列） ============
inline std::vector<int> slidingMax(const std::vector<int>& nums, int k) {
    std::deque<int> dq;
    std::vector<int> result;
    for (int i = 0; i < (int)nums.size(); ++i) {
        while (!dq.empty() && dq.front() <= i - k) dq.pop_front();
        while (!dq.empty() && nums[dq.back()] <= nums[i]) dq.pop_back();
        dq.push_back(i);
        if (i >= k - 1) result.push_back(nums[dq.front()]);
    }
    return result;
}

} // namespace algo_combo
