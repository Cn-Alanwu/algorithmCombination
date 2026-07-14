#pragma once

#include <string>
#include <vector>

namespace algo_combo {

// ============ KMP：计算 LPS (Longest Prefix Suffix) 数组 ============
inline std::vector<int> computeLPS(const std::string& pattern) {
    int m = (int)pattern.size();
    std::vector<int> lps(m, 0);
    for (int i = 1, len = 0; i < m; ) {
        if (pattern[i] == pattern[len])
            lps[i++] = ++len;
        else if (len > 0)
            len = lps[len - 1];
        else
            lps[i++] = 0;
    }
    return lps;
}

// ============ KMP 搜索：返回所有匹配位置 ============
inline std::vector<int> kmpSearch(const std::string& text, const std::string& pattern) {
    std::vector<int> result;
    if (pattern.empty()) return result;
    auto lps = computeLPS(pattern);
    int n = (int)text.size(), m = (int)pattern.size();
    for (int i = 0, j = 0; i < n; ++i) {
        while (j > 0 && text[i] != pattern[j]) j = lps[j - 1];
        if (text[i] == pattern[j]) ++j;
        if (j == m) {
            result.push_back(i - m + 1);
            j = lps[j - 1];
        }
    }
    return result;
}

// ============ Z 函数（扩展 KMP） ============
inline std::vector<int> zFunction(const std::string& s) {
    int n = (int)s.size();
    std::vector<int> z(n, 0);
    for (int i = 1, l = 0, r = 0; i < n; ++i) {
        if (i <= r) z[i] = std::min(r - i + 1, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) ++z[i];
        if (i + z[i] - 1 > r) { l = i; r = i + z[i] - 1; }
    }
    return z;
}

// ============ 字符串最小周期 ============
inline int minPeriod(const std::string& s) {
    int n = (int)s.size();
    auto lps = computeLPS(s);
    int p = n - lps[n - 1];
    return (n % p == 0) ? p : n;
}

} // namespace algo_combo
