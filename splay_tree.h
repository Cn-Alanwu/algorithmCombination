#pragma once

#include <vector>
#include <cstddef>

namespace algo_combo {

template <int MAXN>
class SplayTree {
public:
    struct Node {
        int ch[2], fa, val, sz;
        bool rev;
    };

    Node t[MAXN + 2];
    int root, idx;

    SplayTree() : root(0), idx(2) {
        t[1] = {{0,0}, 0, MINF, 2, false};
        t[2] = {{0,0}, 1, MAXF, 1, false};
    }

    static constexpr int MINF = -2147483647;
    static constexpr int MAXF = 2147483647;

    int newNode(int val) {
        ++idx;
        t[idx] = {{0,0}, 0, val, 1, false};
        return idx;
    }

    void pushUp(int x) { t[x].sz = t[t[x].ch[0]].sz + t[t[x].ch[1]].sz + 1; }

    void pushDown(int x) {
        if (t[x].rev) {
            std::swap(t[x].ch[0], t[x].ch[1]);
            t[t[x].ch[0]].rev ^= 1;
            t[t[x].ch[1]].rev ^= 1;
            t[x].rev = false;
        }
    }

    void rotate(int x) {
        int y = t[x].fa, z = t[y].fa;
        int k = (t[y].ch[1] == x);
        t[z].ch[t[z].ch[1] == y] = x; t[x].fa = z;
        t[y].ch[k] = t[x].ch[k ^ 1]; t[t[x].ch[k ^ 1]].fa = y;
        t[x].ch[k ^ 1] = y; t[y].fa = x;
        pushUp(y); pushUp(x);
    }

    void splay(int x, int goal = 0) {
        while (t[x].fa != goal) {
            int y = t[x].fa, z = t[y].fa;
            if (z != goal)
                (t[y].ch[1] == x) ^ (t[z].ch[1] == y) ? rotate(x) : rotate(y);
            rotate(x);
        }
        if (!goal) root = x;
    }

    int kth(int k) {
        int u = root;
        while (true) {
            pushDown(u);
            int lsz = t[t[u].ch[0]].sz;
            if (lsz >= k) u = t[u].ch[0];
            else if (lsz + 1 == k) { splay(u); return u; }
            else { k -= lsz + 1; u = t[u].ch[1]; }
        }
    }

    void insert(int val) {
        int u = root, f = 0;
        while (u) { f = u; u = t[u].ch[val > t[u].val]; }
        u = newNode(val); t[u].fa = f;
        if (f) t[f].ch[val > t[f].val] = u;
        splay(u);
    }

    int next(int x, int dir) {
        // dir=0 predecessor, dir=1 successor
        kth(x); int u = t[root].ch[dir];
        while (t[u].ch[dir ^ 1]) { pushDown(u); u = t[u].ch[dir ^ 1]; }
        splay(u); return u;
    }

    void erase(int val) {
        int l = next(kth(rank(val)), 0);
        int r = next(kth(rank(val) + 1), 1);
        splay(l); splay(r, l);
        t[r].ch[0] = 0;
        pushUp(r); pushUp(l);
    }

    int rank(int val) {
        int u = root, res = 0;
        while (u) {
            pushDown(u);
            if (t[u].val < val) { res += t[t[u].ch[0]].sz + 1; u = t[u].ch[1]; }
            else u = t[u].ch[0];
        }
        return res;
    }

    int predecessor(int val) { insert(val); int p = t[next(kth(rank(val)), 0)].val; erase(val); return p; }
    int successor(int val)     { insert(val); int s = t[next(kth(rank(val) + 1), 1)].val; erase(val); return s; }

    void reverseRange(int l, int r) {
        int L = kth(l), R = kth(r + 2);
        splay(L); splay(R, L);
        t[t[R].ch[0]].rev ^= 1;
    }

    // split into [1..k] and [k+1..n]; returns root of second tree
    int split(int k) {
        int u = kth(k + 1); // +1 for -inf sentinel
        splay(u);
        int r2 = t[u].ch[1];
        t[r2].fa = 0; t[u].ch[1] = 0;
        pushUp(u);
        return r2;
    }

    void merge(int r2) {
        int u = root;
        while (t[u].ch[1]) { pushDown(u); u = t[u].ch[1]; }
        splay(u);
        t[u].ch[1] = r2; t[r2].fa = u;
        pushUp(u);
    }
};

} // namespace algo_combo
