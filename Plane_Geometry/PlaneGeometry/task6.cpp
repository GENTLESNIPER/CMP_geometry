#include "task6.h"

#include <cmath>
#include <algorithm>
#include <vector>
#include <array>

namespace
{
struct Tri
{
    int a, b, c;
};

struct Edge
{
    int u, v;
};

double orient2d(const Task6Point& a, const Task6Point& b, const Task6Point& c)
{
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}

bool inCircleCCW(const Task6Point& a, const Task6Point& b, const Task6Point& c, const Task6Point& p)
{
    double ax = a.x - p.x;
    double ay = a.y - p.y;
    double bx = b.x - p.x;
    double by = b.y - p.y;
    double cx = c.x - p.x;
    double cy = c.y - p.y;

    double det =
        (ax * ax + ay * ay) * (bx * cy - by * cx)
        - (bx * bx + by * by) * (ax * cy - ay * cx)
        + (cx * cx + cy * cy) * (ax * by - ay * bx);

    return det > 1e-12;
}

Tri makeCCW(int a, int b, int c, const std::vector<Task6Point>& pts)
{
    if (orient2d(pts[a], pts[b], pts[c]) > 0) return {a, b, c};
    return {a, c, b};
}

bool sameUndirected(const Edge& e1, const Edge& e2)
{
    return (e1.u == e2.u && e1.v == e2.v) || (e1.u == e2.v && e1.v == e2.u);
}
}

std::vector<std::array<int, 3>> delaunayTriangulation(const std::vector<Task6Point>& points)
{
    int n = static_cast<int>(points.size());
    if (n < 3) return {};

    std::vector<Task6Point> pts = points;

    double minx = pts[0].x, maxx = pts[0].x;
    double miny = pts[0].y, maxy = pts[0].y;
    for (int i = 1; i < n; ++i) {
        minx = std::min(minx, pts[i].x);
        maxx = std::max(maxx, pts[i].x);
        miny = std::min(miny, pts[i].y);
        maxy = std::max(maxy, pts[i].y);
    }

    double dx = maxx - minx;
    double dy = maxy - miny;
    double d = std::max(dx, dy);
    double cx = (minx + maxx) * 0.5;
    double cy = (miny + maxy) * 0.5;

    Task6Point p1{cx - 20.0 * d, cy - 20.0 * d};
    Task6Point p2{cx,           cy + 20.0 * d};
    Task6Point p3{cx + 20.0 * d, cy - 20.0 * d};

    int i1 = n;
    int i2 = n + 1;
    int i3 = n + 2;

    pts.push_back(p1);
    pts.push_back(p2);
    pts.push_back(p3);

    std::vector<Tri> tris;
    tris.push_back(makeCCW(i1, i2, i3, pts));

    for (int pi = 0; pi < n; ++pi) {
        const Task6Point& p = pts[pi];

        std::vector<int> bad;
        bad.reserve(tris.size());

        for (int ti = 0; ti < (int)tris.size(); ++ti) {
            Tri t = tris[ti];
            Tri ccw = makeCCW(t.a, t.b, t.c, pts);
            if (inCircleCCW(pts[ccw.a], pts[ccw.b], pts[ccw.c], p))
                bad.push_back(ti);
        }

        std::vector<Edge> polygon;
        polygon.reserve(bad.size() * 3);

        for (int idx : bad) {
            Tri t = tris[idx];
            polygon.push_back({t.a, t.b});
            polygon.push_back({t.b, t.c});
            polygon.push_back({t.c, t.a});
        }

        std::vector<Edge> boundary;
        boundary.reserve(polygon.size());

        for (int i = 0; i < (int)polygon.size(); ++i) {
            bool dup = false;
            for (int j = 0; j < (int)polygon.size(); ++j) {
                if (i == j) continue;
                if (sameUndirected(polygon[i], polygon[j])) { dup = true; break; }
            }
            if (!dup) boundary.push_back(polygon[i]);
        }

        std::vector<char> isBad(tris.size(), 0);
        for (int idx : bad) isBad[idx] = 1;

        std::vector<Tri> kept;
        kept.reserve(tris.size());
        for (int ti = 0; ti < (int)tris.size(); ++ti) {
            if (!isBad[ti]) kept.push_back(tris[ti]);
        }
        tris.swap(kept);

        for (const Edge& e : boundary) {
            Tri nt = makeCCW(e.u, e.v, pi, pts);
            tris.push_back(nt);
        }
    }

    std::vector<std::array<int, 3>> out;
    out.reserve(tris.size());

    for (const Tri& t : tris) {
        if (t.a >= n || t.b >= n || t.c >= n) continue;
        if (std::abs(orient2d(pts[t.a], pts[t.b], pts[t.c])) < 1e-12) continue;
        out.push_back({t.a, t.b, t.c});
    }

    return out;
}
