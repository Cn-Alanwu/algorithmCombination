#pragma once

#include <vector>
#include <algorithm>

namespace algo_combo {

template <typename T>
class ConvexHullTrickMin {
    struct Line { T m, b; };
    std::vector<Line> hull;
    int ptr;

    T intersect(const Line& a, const Line& b) {
        return (b.b - a.b) / (a.m - b.m);
    }

public:
    ConvexHullTrickMin() : ptr(0) {}

    // slopes must be added in decreasing order (for min query)
    void addLine(T m, T b) {
        Line cur = {m, b};
        while (hull.size() >= 2) {
            int sz = (int)hull.size();
            if (intersect(hull[sz - 2], hull[sz - 1]) >= intersect(hull[sz - 1], cur))
                hull.pop_back();
            else break;
        }
        hull.push_back(cur);
    }

    // query x must be non-decreasing
    T query(T x) {
        while (ptr + 1 < (int)hull.size() && intersect(hull[ptr], hull[ptr + 1]) < x)
            ++ptr;
        return hull[ptr].m * x + hull[ptr].b;
    }
};

template <typename T>
class LiChaoTree {
    struct Line { T m, b; };
    static constexpr T INF = 1e18;

    struct Node {
        Line line;
        int lc, rc;
        Node() : line({0, INF}), lc(0), rc(0) {}
    };

    std::vector<Node> tree;
    T xMin, xMax;

    T eval(const Line& l, T x) { return l.m * x + l.b; }

    void insert(int& idx, T l, T r, Line cur) {
        if (!idx) { idx = (int)tree.size(); tree.emplace_back(); tree[idx].line = cur; return; }
        T mid = l + (r - l) / 2;
        bool left = eval(cur, l) < eval(tree[idx].line, l);
        bool midv = eval(cur, mid) < eval(tree[idx].line, mid);
        if (midv) std::swap(tree[idx].line, cur);
        if (r - l <= 1) return;
        if (left != midv) insert(tree[idx].lc, l, mid, cur);
        else insert(tree[idx].rc, mid + 1, r, cur);
    }

    T query(int idx, T l, T r, T x) {
        if (!idx) return INF;
        T res = eval(tree[idx].line, x);
        if (r - l <= 1) return res;
        T mid = l + (r - l) / 2;
        if (x <= mid) res = std::min(res, query(tree[idx].lc, l, mid, x));
        else res = std::min(res, query(tree[idx].rc, mid + 1, r, x));
        return res;
    }

public:
    LiChaoTree(T _xMin, T _xMax) : xMin(_xMin), xMax(_xMax) {
        tree.reserve(16);
        tree.emplace_back(); // dummy root at 0
    }

    void addLine(T m, T b) { int root = 0; insert(root, xMin, xMax, {m, b}); }
    void addSegment(T l, T r, T m, T b) {
        // simplified: insert as line; segment variant can be added similarly
        addLine(m, b);
    }
    T queryMin(T x) { return query(0, xMin, xMax, x); }
};

} // namespace algo_combo
