#pragma once

#include <vector>
#include <algorithm>
#include <cmath>
#include <limits>

namespace algo_combo {

constexpr double EPS = 1e-9;

inline int sgn(double x) { return (x > EPS) - (x < -EPS); }

struct Point {
    double x, y;
    Point() : x(0), y(0) {}
    Point(double _x, double _y) : x(_x), y(_y) {}

    Point operator+(const Point& o) const { return {x + o.x, y + o.y}; }
    Point operator-(const Point& o) const { return {x - o.x, y - o.y}; }
    Point operator*(double k) const { return {x * k, y * k}; }
    Point operator/(double k) const { return {x / k, y / k}; }

    double dot(const Point& o) const { return x * o.x + y * o.y; }
    double cross(const Point& o) const { return x * o.y - y * o.x; }
    double len() const { return std::sqrt(x * x + y * y); }
    double len2() const { return x * x + y * y; }
    double angle() const { return std::atan2(y, x); }
    Point rotate(double a) const { double c = cos(a), s = sin(a); return {x * c - y * s, x * s + y * c}; }
    double dist(const Point& o) const { return (*this - o).len(); }

    bool operator<(const Point& o) const { return sgn(x - o.x) ? x < o.x : y < o.y; }
    bool operator==(const Point& o) const { return !sgn(x - o.x) && !sgn(y - o.y); }
};

// Andrew's monotone chain
std::vector<Point> convexHull(std::vector<Point> pts) {
    if (pts.size() <= 1) return pts;
    std::sort(pts.begin(), pts.end());
    int n = (int)pts.size();
    std::vector<Point> hull(2 * n);
    int k = 0;
    for (int i = 0; i < n; ++i) {
        while (k >= 2 && sgn((hull[k - 1] - hull[k - 2]).cross(pts[i] - hull[k - 2])) <= 0) --k;
        hull[k++] = pts[i];
    }
    for (int i = n - 2, t = k + 1; i >= 0; --i) {
        while (k >= t && sgn((hull[k - 1] - hull[k - 2]).cross(pts[i] - hull[k - 2])) <= 0) --k;
        hull[k++] = pts[i];
    }
    hull.resize(k - 1);
    return hull;
}

double polygonArea(const std::vector<Point>& poly) {
    double area = 0;
    int n = (int)poly.size();
    for (int i = 0; i < n; ++i)
        area += poly[i].cross(poly[(i + 1) % n]);
    return std::abs(area) / 2.0;
}

// Ray casting
bool pointInPolygon(const std::vector<Point>& poly, const Point& p) {
    int n = (int)poly.size(), cnt = 0;
    for (int i = 0; i < n; ++i) {
        Point a = poly[i], b = poly[(i + 1) % n];
        if (sgn((p - a).cross(b - a)) == 0 && sgn((p - a).dot(p - b)) <= 0) return true;
        if (a.y > b.y) std::swap(a, b);
        if (sgn(p.y - a.y) > 0 && sgn(p.y - b.y) <= 0 && sgn((p - a).cross(b - a)) < 0) cnt ^= 1;
    }
    return cnt;
}

// Half-plane intersection (lines: p + t*dir, left side is valid)
struct LineH {
    Point p, v; double angle;
    LineH() {}
    LineH(const Point& _p, const Point& _v) : p(_p), v(_v) { angle = std::atan2(v.y, v.x); }
    bool operator<(const LineH& o) const { return sgn(angle - o.angle) ? angle < o.angle : sgn(v.cross(o.p - p)) < 0; }
};

std::vector<Point> halfplaneIntersection(std::vector<LineH> lines) {
    std::sort(lines.begin(), lines.end());
    int n = (int)lines.size(), h = 0, t = 0;
    std::vector<LineH> q(n + 1);
    std::vector<Point> pts(n + 1);
    q[0] = lines[0];
    for (int i = 1; i < n; ++i) {
        if (!sgn(lines[i].angle - lines[i - 1].angle)) continue;
        while (h < t && sgn(lines[i].v.cross(pts[t - 1] - lines[i].p)) <= 0) --t;
        while (h < t && sgn(lines[i].v.cross(pts[h] - lines[i].p)) <= 0) ++h;
        q[++t] = lines[i];
        if (h < t) pts[t - 1] = intersect(q[t - 1], q[t]);
    }
    while (h < t && sgn(q[h].v.cross(pts[t - 1] - q[h].p)) <= 0) --t;
    if (t - h <= 1) return {};
    pts[t] = intersect(q[h], q[t]);
    return std::vector<Point>(pts.begin() + h, pts.begin() + t + 1);

    auto intersect = [](const LineH& a, const LineH& b) -> Point {
        Point u = a.p - b.p;
        double t = b.v.cross(u) / a.v.cross(b.v);
        return a.p + a.v * t;
    };
    // Note: intersect lambda defined here for clarity; in production, extract as static helper
}

// Closest pair (divide & conquer)
double closestPair(std::vector<Point>& pts) {
    std::sort(pts.begin(), pts.end(), [](const Point& a, const Point& b) { return a.x < b.x; });
    std::vector<Point> tmp(pts.size());

    auto solve = [&](auto&& self, int l, int r) -> double {
        if (r - l <= 1) return 1e18;
        int m = (l + r) / 2;
        double mx = pts[m].x;
        double d = std::min(self(self, l, m), self(self, m, r));
        std::merge(pts.begin() + l, pts.begin() + m, pts.begin() + m, pts.begin() + r, tmp.begin(),
                   [](const Point& a, const Point& b) { return a.y < b.y; });
        std::copy(tmp.begin(), tmp.begin() + (r - l), pts.begin() + l);
        int cnt = 0;
        for (int i = l; i < r; ++i)
            if (std::abs(pts[i].x - mx) < d)
                tmp[cnt++] = pts[i];
        for (int i = 0; i < cnt; ++i)
            for (int j = i + 1; j < cnt && tmp[j].y - tmp[i].y < d; ++j)
                d = std::min(d, tmp[i].dist(tmp[j]));
        return d;
    };
    return solve(solve, 0, (int)pts.size());
}

} // namespace algo_combo
