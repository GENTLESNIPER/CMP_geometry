#include "task5.h"

#include <algorithm>
#include <vector>

namespace
{
bool pointLess(const Task5Point &a, const Task5Point &b)
{
    if (a.x < b.x) return true;
    if (a.x > b.x) return false;
    return a.y < b.y;
}

double cross(const Task5Point &o, const Task5Point &a, const Task5Point &b)
{
    return (a.x - o.x) * (b.y - o.y) - (a.y - o.y) * (b.x - o.x);
}
}

std::vector<Task5Point> computeConvexHull(std::vector<Task5Point> pts)
{
    const int n = static_cast<int>(pts.size());
    if (n <= 1) return pts;

    std::sort(pts.begin(), pts.end(), pointLess);

    std::vector<Task5Point> h;
    h.reserve(2 * n);

    for (int i = 0; i < n; ++i) {
        while (h.size() >= 2 && cross(h[h.size() - 2], h[h.size() - 1], pts[i]) <= 0)
            h.pop_back();
        h.push_back(pts[i]);
    }

    const std::size_t t = h.size() + 1;

    for (int i = n - 2; i >= 0; --i) {
        while (h.size() >= t && cross(h[h.size() - 2], h[h.size() - 1], pts[i]) <= 0)
            h.pop_back();
        h.push_back(pts[i]);
    }

    h.pop_back();
    return h;
}
