#include "task789.h"
#include <algorithm>
#include <cmath>

static double cross(const Task789Point& a, const Task789Point& b, const Task789Point& c)
{
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}

static double area2(const std::vector<Task789Point>& p)
{
    double s = 0.0;
    for (size_t i = 0; i < p.size(); ++i) {
        const auto& a = p[i];
        const auto& b = p[(i + 1) % p.size()];
        s += a.x * b.y - a.y * b.x;
    }
    return s;
}

static void makeCCW(std::vector<Task789Point>& p)
{
    if (p.size() >= 3 && area2(p) < 0.0)
        std::reverse(p.begin(), p.end());
}

std::vector<Task789Point> task789ConvexHull(std::vector<Task789Point> pts)
{
    if (pts.size() < 3) return pts;

    std::sort(pts.begin(), pts.end(), [](const Task789Point& a, const Task789Point& b) {
        if (a.x < b.x) return true;
        if (a.x > b.x) return false;
        return a.y < b.y;
    });

    std::vector<Task789Point> h;
    h.reserve(pts.size() * 2);

    for (const auto& p : pts) {
        while (h.size() >= 2 && cross(h[h.size()-2], h.back(), p) <= 0)
            h.pop_back();
        h.push_back(p);
    }

    size_t t = h.size() + 1;
    for (int i = (int)pts.size() - 2; i >= 0; --i) {
        const auto& p = pts[i];
        while (h.size() >= t && cross(h[h.size()-2], h.back(), p) <= 0)
            h.pop_back();
        h.push_back(p);
    }

    h.pop_back();
    makeCCW(h);
    return h;
}

static Task789Point lineIntersect(
    const Task789Point& p1, const Task789Point& p2,
    const Task789Point& p3, const Task789Point& p4)
{
    double A1 = p2.y - p1.y;
    double B1 = p1.x - p2.x;
    double C1 = A1 * p1.x + B1 * p1.y;

    double A2 = p4.y - p3.y;
    double B2 = p3.x - p4.x;
    double C2 = A2 * p3.x + B2 * p3.y;

    double det = A1 * B2 - A2 * B1;
    return {(B2*C1 - B1*C2) / det, (A1*C2 - A2*C1) / det};
}

static bool insideLeft(const Task789Point& a, const Task789Point& b, const Task789Point& p)
{
    return cross(a, b, p) >= 0.0;
}

std::vector<Task789Point> task789IntersectionConvex(
    const std::vector<Task789Point>& subj,
    const std::vector<Task789Point>& clip)
{
    if (subj.size() < 3 || clip.size() < 3) return {};

    std::vector<Task789Point> out = subj;
    makeCCW(out);

    std::vector<Task789Point> cl = clip;
    makeCCW(cl);

    for (size_t i = 0; i < cl.size(); ++i) {
        Task789Point A = cl[i];
        Task789Point B = cl[(i + 1) % cl.size()];

        std::vector<Task789Point> input = out;
        out.clear();
        if (input.empty()) break;

        Task789Point S = input.back();
        for (const auto& E : input) {
            bool Ein = insideLeft(A, B, E);
            bool Sin = insideLeft(A, B, S);

            if (Ein) {
                if (!Sin) out.push_back(lineIntersect(S, E, A, B));
                out.push_back(E);
            } else if (Sin) {
                out.push_back(lineIntersect(S, E, A, B));
            }
            S = E;
        }
    }

    return out;
}

std::vector<Task789Point> task789UnionApprox(
    const std::vector<Task789Point>& a,
    const std::vector<Task789Point>& b)
{
    std::vector<Task789Point> pts = a;
    pts.insert(pts.end(), b.begin(), b.end());
    return task789ConvexHull(std::move(pts));
}

std::vector<Task789Point> task789DifferenceApprox(
    const std::vector<Task789Point>& a,
    const std::vector<Task789Point>& b)
{
    if (a.size() < 3) return {};
    if (b.size() < 3) return a;

    std::vector<Task789Point> out = a;
    makeCCW(out);

    std::vector<Task789Point> cl = b;
    makeCCW(cl);

    for (size_t i = 0; i < cl.size(); ++i) {
        Task789Point A = cl[i];
        Task789Point B = cl[(i + 1) % cl.size()];

        std::vector<Task789Point> input = out;
        out.clear();
        if (input.empty()) break;

        Task789Point S = input.back();
        for (const auto& E : input) {
            bool Ein = insideLeft(A, B, E);
            bool Sin = insideLeft(A, B, S);

            if (!Ein) {
                if (Sin) out.push_back(lineIntersect(S, E, A, B));
                out.push_back(E);
            } else if (!Sin) {
                out.push_back(lineIntersect(S, E, A, B));
            }

            S = E;
        }
    }

    return out;
}
