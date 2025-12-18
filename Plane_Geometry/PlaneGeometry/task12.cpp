#include "task12.h"
#include <cmath>
#include <limits>
#include <algorithm>

namespace {

constexpr double EPS = 1e-9;

static inline Point subP(const Point& a, const Point& b) { return {a.x - b.x, a.y - b.y}; }
static inline double dotP(const Point& a, const Point& b) { return a.x*b.x + a.y*b.y; }
static inline double crossP(const Point& a, const Point& b) { return a.x*b.y - a.y*b.x; }
static inline double norm2P(const Point& a) { return dotP(a,a); }

static double orient(const Point& a, const Point& b, const Point& c) {
    return crossP(subP(b,a), subP(c,a));
}

static bool onSegment(const Point& p, const Point& a, const Point& b) {
    if (std::fabs(orient(a,b,p)) > 1e-8) return false;
    double t = dotP(subP(p,a), subP(b,a));
    if (t < -1e-8) return false;
    double ab2 = norm2P(subP(b,a));
    if (t - ab2 > 1e-8) return false;
    return true;
}

static bool pointInPolygonEvenOdd(const std::vector<Point>& poly, const Point& p) {
    bool inside = false;
    int n = (int)poly.size();
    if (n < 3) return false;

    for (int i=0, j=n-1; i<n; j=i++) {
        const Point& a = poly[j];
        const Point& b = poly[i];

        if (onSegment(p, a, b)) return true;

        bool crosses = ((a.y > p.y) != (b.y > p.y));
        if (crosses) {
            double xInt = a.x + (b.x - a.x) * (p.y - a.y) / (b.y - a.y);
            if (xInt > p.x) inside = !inside;
        }
    }
    return inside;
}

} // namespace

double minPairDistance12(const std::vector<Point>& poly)
{
    if (poly.size() < 2) return 0.0;
    double best = std::numeric_limits<double>::infinity();
    for (int i=0;i<(int)poly.size();++i){
        for (int j=i+1;j<(int)poly.size();++j){
            double dx = poly[i].x - poly[j].x;
            double dy = poly[i].y - poly[j].y;
            double d = std::sqrt(dx*dx + dy*dy);
            if (d < best) best = d;
        }
    }
    if (!std::isfinite(best)) return 0.0;
    return best;
}

double distancePointToSegment12(const Point& p, const Point& a, const Point& b)
{
    double abx = b.x - a.x;
    double aby = b.y - a.y;
    double ab2 = abx*abx + aby*aby;

    if (ab2 < EPS) {
        double dx = p.x - a.x;
        double dy = p.y - a.y;
        return std::sqrt(dx*dx + dy*dy);
    }

    double apx = p.x - a.x;
    double apy = p.y - a.y;
    double t = (apx*abx + apy*aby) / ab2;
    t = std::max(0.0, std::min(1.0, t));

    double projx = a.x + abx*t;
    double projy = a.y + aby*t;

    double dx = p.x - projx;
    double dy = p.y - projy;
    return std::sqrt(dx*dx + dy*dy);
}

PointPos12 classifyPointVsPolygon12(const std::vector<Point>& poly, const Point& q, double delta)
{
    int n = (int)poly.size();
    if (n < 3) return PointPos12::Outside;

    for (int i=0;i<n;i++){
        if (onSegment(q, poly[i], poly[(i+1)%n])) return PointPos12::OnBoundary;
    }

    bool inside = pointInPolygonEvenOdd(poly, q);

    double minDist = std::numeric_limits<double>::infinity();
    for (int i=0;i<n;i++){
        double d = distancePointToSegment12(q, poly[i], poly[(i+1)%n]);
        if (d < minDist) minDist = d;
    }

    if (minDist <= delta) return PointPos12::NearBoundary;
    return inside ? PointPos12::Inside : PointPos12::Outside;
}
