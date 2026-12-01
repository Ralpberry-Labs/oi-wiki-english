#pragma once
#include <algorithm>
#include <vector>

// Integer 2D geometry: exact with long long coordinates up to about 1e9.
struct P {
    long long x, y;
    P operator-(const P &o) const { return {x - o.x, y - o.y}; }
    bool operator<(const P &o) const { return x < o.x || (x == o.x && y < o.y); }
    bool operator==(const P &o) const { return x == o.x && y == o.y; }
};

inline long long cross(const P &a, const P &b) { return a.x * b.y - a.y * b.x; }
// > 0: a->b->c turns left (counter-clockwise), < 0: right, 0: collinear.
inline long long orient(const P &a, const P &b, const P &c) { return cross(b - a, c - a); }

// Twice the signed area of a polygon (positive when the vertices are counter-clockwise).
inline long long area2(const std::vector<P> &poly) {
    long long s = 0;
    for (size_t i = 0; i < poly.size(); ++i) s += cross(poly[i], poly[(i + 1) % poly.size()]);
    return s;
}

// Andrew's monotone chain convex hull, counter-clockwise, without collinear points. O(n log n).
inline std::vector<P> convex_hull(std::vector<P> pts) {
    std::sort(pts.begin(), pts.end());
    pts.erase(std::unique(pts.begin(), pts.end()), pts.end());
    if (pts.size() < 3) return pts;
    std::vector<P> hull(2 * pts.size());
    size_t k = 0;
    for (size_t i = 0; i < pts.size(); ++i) {
        while (k >= 2 && orient(hull[k - 2], hull[k - 1], pts[i]) <= 0) --k;
        hull[k++] = pts[i];
    }
    for (size_t i = pts.size() - 1, t = k + 1; i-- > 0;) {
        while (k >= t && orient(hull[k - 2], hull[k - 1], pts[i]) <= 0) --k;
        hull[k++] = pts[i];
    }
    hull.resize(k - 1);
    return hull;
}

// Do closed segments ab and cd intersect?
inline bool segments_intersect(P a, P b, P c, P d) {
    auto sgn = [](long long v) { return (v > 0) - (v < 0); };
    int o1 = sgn(orient(a, b, c)), o2 = sgn(orient(a, b, d)), o3 = sgn(orient(c, d, a)), o4 = sgn(orient(c, d, b));
    auto on_seg = [](P p, P q, P r) {  // r on segment pq, given collinear
        return std::min(p.x, q.x) <= r.x && r.x <= std::max(p.x, q.x) && std::min(p.y, q.y) <= r.y && r.y <= std::max(p.y, q.y);
    };
    if (o1 != o2 && o3 != o4) return true;
    if (o1 == 0 && on_seg(a, b, c)) return true;
    if (o2 == 0 && on_seg(a, b, d)) return true;
    if (o3 == 0 && on_seg(c, d, a)) return true;
    if (o4 == 0 && on_seg(c, d, b)) return true;
    return false;
}
