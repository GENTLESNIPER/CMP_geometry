#include "task11.h"
#include <algorithm>
#include <cmath>
#include <limits>

namespace {

constexpr double EPS = 1e-9;

static inline Point operator-(const Point& a, const Point& b){ return {a.x-b.x, a.y-b.y}; }
static inline Point operator+(const Point& a, const Point& b){ return {a.x+b.x, a.y+b.y}; }
static inline Point operator*(const Point& a, double k){ return {a.x*k, a.y*k}; }

static inline double dot(const Point& a, const Point& b){ return a.x*b.x + a.y*b.y; }
static inline double cross(const Point& a, const Point& b){ return a.x*b.y - a.y*b.x; }

static inline double norm2(const Point& a){ return dot(a,a); }

static bool lexCmp(const Point& a, const Point& b) {
    if (a.x < b.x - EPS) return true;
    if (a.x > b.x + EPS) return false;
    return a.y < b.y - EPS;
}

static bool eqPt(const Point& a, const Point& b) {
    return std::fabs(a.x-b.x) <= EPS && std::fabs(a.y-b.y) <= EPS;
}

static double orient(const Point& a, const Point& b, const Point& c) {
    return cross(b-a, c-a);
}

static bool onSegment(const Point& p, const Point& a, const Point& b) {
    if (std::fabs(orient(a,b,p)) > 1e-8) return false;
    double t = dot(p-a, b-a);
    if (t < -1e-8) return false;
    double ab2 = norm2(b-a);
    if (t - ab2 > 1e-8) return false;
    return true;
}

} // namespace

Points convexHull(Points pts)
{
    if (pts.size() <= 1) return pts;

    std::sort(pts.begin(), pts.end(), lexCmp);
    pts.erase(std::unique(pts.begin(), pts.end(), eqPt), pts.end());

    if (pts.size() <= 2) return pts;

    Points lo, up;
    for (auto& p : pts) {
        while (lo.size() >= 2 && orient(lo[lo.size()-2], lo.back(), p) <= EPS) lo.pop_back();
        lo.push_back(p);
    }
    for (int i=(int)pts.size()-1;i>=0;--i) {
        auto p = pts[i];
        while (up.size() >= 2 && orient(up[up.size()-2], up.back(), p) <= EPS) up.pop_back();
        up.push_back(p);
    }

    lo.pop_back();
    up.pop_back();
    lo.insert(lo.end(), up.begin(), up.end());
    return lo;
}

double minPairDistance(const Points& pts)
{
    if (pts.size() < 2) return 0.0;
    double best = std::numeric_limits<double>::infinity();
    for (int i=0;i<(int)pts.size();++i){
        for (int j=i+1;j<(int)pts.size();++j){
            double d = std::sqrt(norm2(pts[i]-pts[j]));
            if (d < best) best = d;
        }
    }
    if (!std::isfinite(best)) return 0.0;
    return best;
}

double distancePointToSegment(const Point& p, const Point& a, const Point& b)
{
    Point ab = b-a;
    double ab2 = norm2(ab);
    if (ab2 < EPS) return std::sqrt(norm2(p-a));
    double t = dot(p-a, ab) / ab2;
    t = std::max(0.0, std::min(1.0, t));
    Point proj = a + ab*t;
    return std::sqrt(norm2(p - proj));
}

PointPos classifyPointVsConvexPolygon(const Points& hull, const Point& q, double delta)
{
    int n = (int)hull.size();
    if (n < 3) return PointPos::Outside;

    for (int i=0;i<n;++i){
        if (onSegment(q, hull[i], hull[(i+1)%n])) return PointPos::OnBoundary;
    }

    bool allLeft = true;
    bool allRight = true;
    for (int i=0;i<n;++i){
        double s = orient(hull[i], hull[(i+1)%n], q);
        if (s < -EPS) allLeft = false;
        if (s > EPS)  allRight = false;
    }
    bool inside = allLeft || allRight;

    double minDist = std::numeric_limits<double>::infinity();
    for (int i=0;i<n;++i){
        double d = distancePointToSegment(q, hull[i], hull[(i+1)%n]);
        if (d < minDist) minDist = d;
    }

    if (minDist <= delta) return PointPos::NearBoundary;
    return inside ? PointPos::Inside : PointPos::Outside;
}
