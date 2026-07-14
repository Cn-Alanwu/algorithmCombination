#pragma once

#include <vector>
#include <string>
#include <cstring>
#include <algorithm>

namespace algo_combo {

class SuffixAutomaton {
public:
    struct State {
        int len, link;
        int nxt[26];
    };

    std::vector<State> st;
    int last;

    SuffixAutomaton() {
        st.push_back({0, -1, {}});
        std::memset(st[0].nxt, -1, sizeof(st[0].nxt));
        last = 0;
    }

    void extend(char c) {
        int cur = (int)st.size();
        int p = last, x = c - 'a';
        st.push_back({st[last].len + 1, 0, {}});
        std::memset(st[cur].nxt, -1, sizeof(st[cur].nxt));

        while (p != -1 && st[p].nxt[x] == -1) {
            st[p].nxt[x] = cur;
            p = st[p].link;
        }
        if (p == -1) st[cur].link = 0;
        else {
            int q = st[p].nxt[x];
            if (st[p].len + 1 == st[q].len) st[cur].link = q;
            else {
                int clone = (int)st.size();
                st.push_back({st[p].len + 1, st[q].link, {}});
                std::memcpy(st[clone].nxt, st[q].nxt, sizeof(st[q].nxt));
                while (p != -1 && st[p].nxt[x] == q) {
                    st[p].nxt[x] = clone;
                    p = st[p].link;
                }
                st[q].link = st[cur].link = clone;
            }
        }
        last = cur;
    }

    void build(const std::string& s) {
        for (char c : s) extend(c);
    }

    long long distinctSubstrings() {
        long long ans = 0;
        for (size_t i = 1; i < st.size(); ++i)
            ans += st[i].len - st[st[i].link].len;
        return ans;
    }

    int longestCommonSubstring(const std::string& t) {
        int u = 0, cur = 0, best = 0;
        for (char c : t) {
            int x = c - 'a';
            while (u && st[u].nxt[x] == -1) { u = st[u].link; cur = st[u].len; }
            if (st[u].nxt[x] != -1) { u = st[u].nxt[x]; ++cur; }
            else { u = 0; cur = 0; }
            best = std::max(best, cur);
        }
        return best;
    }

    std::string kthSubstring(long long k) {
        int m = (int)st.size();
        std::vector<int> cnt(m, 0), ord(m);
        std::vector<long long> dp(m, 0);
        for (int i = 0; i < m; ++i) cnt[st[i].len]++;
        for (int i = 1; i < m; ++i) cnt[i] += cnt[i - 1];
        for (int i = 0; i < m; ++i) ord[--cnt[st[i].len]] = i;

        for (int i = m - 1; i >= 0; --i) {
            int u = ord[i];
            dp[u] = 1;
            for (int c = 0; c < 26; ++c)
                if (st[u].nxt[c] != -1)
                    dp[u] += dp[st[u].nxt[c]];
        }

        std::string res;
        int u = 0;
        while (k > 0) {
            for (int c = 0; c < 26; ++c) {
                int v = st[u].nxt[c];
                if (v == -1) continue;
                if (dp[v] >= k) { res += (char)('a' + c); u = v; --k; break; }
                k -= dp[v];
            }
            if (k == 0) break;
        }
        return res;
    }

    std::vector<int> endposSizes() {
        int m = (int)st.size();
        std::vector<int> cnt(m, 0), ord(m), sz(m, 0);
        for (int i = 0; i < m; ++i) cnt[st[i].len]++;
        for (int i = 1; i < m; ++i) cnt[i] += cnt[i - 1];
        for (int i = 0; i < m; ++i) ord[--cnt[st[i].len]] = i;

        int u = 0;
        for (char c : /* need to rebuild if called standalone; store original string */
             std::string()) { u = st[u].nxt[c - 'a']; sz[u] = 1; }
        for (int i = 0; i < m; ++i) sz[i] = 0;
        // endpos requires storing original string; provide topo order for external use
        return ord;
    }
};

} // namespace algo_combo
