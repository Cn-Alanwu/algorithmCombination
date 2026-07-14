#pragma once

#include <vector>
#include <string>
#include <algorithm>
#include <cstring>

namespace algo_combo {

// Manacher: returns radii array; radius i = longest palindrome centered at i (odd) or i+0.5 (even)
inline std::vector<int> manacher(const std::string& s) {
    std::string t = "#";
    for (char c : s) { t += c; t += '#'; }
    int n = (int)t.size();
    std::vector<int> p(n, 0);
    int c = 0, r = 0;
    for (int i = 0; i < n; ++i) {
        int mir = 2 * c - i;
        if (i < r) p[i] = std::min(r - i, p[mir]);
        while (i + p[i] + 1 < n && i - p[i] - 1 >= 0 && t[i + p[i] + 1] == t[i - p[i] - 1])
            ++p[i];
        if (i + p[i] > r) { c = i; r = i + p[i]; }
    }
    return p;
}

// Palindromic Tree (Eertree)
class PalindromicTree {
public:
    struct Node {
        int len, fail, cnt;
        int nxt[26];
    };

    std::vector<Node> tree;
    std::string s;
    int last;

    PalindromicTree() {
        // node 0: even root (len=0), node 1: odd root (len=-1)
        tree.resize(2);
        tree[0] = {0, 1, 0, {}};
        tree[1] = {-1, 1, 0, {}};
        std::memset(tree[0].nxt, 0, sizeof(tree[0].nxt));
        std::memset(tree[1].nxt, 0, sizeof(tree[1].nxt));
        last = 0;
    }

    int getFail(int u, int pos) {
        while (pos - tree[u].len - 1 < 0 || s[pos - tree[u].len - 1] != s[pos])
            u = tree[u].fail;
        return u;
    }

    int add(char c) {
        s += c; int pos = (int)s.size() - 1;
        int x = c - 'a';
        int cur = getFail(last, pos);
        if (!tree[cur].nxt[x]) {
            int now = (int)tree.size();
            tree.push_back({tree[cur].len + 2, 0, 1, {}});
            std::memset(tree[now].nxt, 0, sizeof(tree[now].nxt));
            tree[now].fail = tree[getFail(tree[cur].fail, pos)].nxt[x];
            if (tree[now].fail == 0) tree[now].fail = 0; // keep fail valid
            tree[cur].nxt[x] = now;
        }
        last = tree[cur].nxt[x];
        tree[last].cnt++;
        return last;
    }

    // Call after all adds to accumulate counts
    void count() {
        for (int i = (int)tree.size() - 1; i >= 0; --i)
            tree[tree[i].fail].cnt += tree[i].cnt;
    }

    int distinctCount() const { return (int)tree.size() - 2; }
};

} // namespace algo_combo
