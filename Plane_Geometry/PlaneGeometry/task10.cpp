#include "task10.h"
#include <cmath>
#include <algorithm>
#include <unordered_map>
#include <limits>

namespace {

constexpr double EPS = 1e-9;
constexpr double SNAP = 1e-8;

static inline Point operator+(const Point& a, const Point& b){ return {a.x+b.x, a.y+b.y}; }
static inline Point operator-(const Point& a, const Point& b){ return {a.x-b.x, a.y-b.y}; }
static inline Point operator*(const Point& a, double k){ return {a.x*k, a.y*k}; }

static inline double dot(const Point& a, const Point& b){ return a.x*b.x + a.y*b.y; }
static inline double cross(const Point& a, const Point& b){ return a.x*b.y - a.y*b.x; }
static inline double norm2(const Point& a){ return dot(a,a); }

static inline double angleOf(const Point& v){ return std::atan2(v.y, v.x); }

static inline Point leftNormal(const Point& v){
    double l = std::sqrt(v.x*v.x + v.y*v.y);
    if (l < EPS) return {0,0};
    return {-v.y/l, v.x/l};
}

static inline long long q(double v) { return (long long)std::llround(v / SNAP); }

struct VKey {
    long long xq, yq;
    bool operator==(const VKey& o) const { return xq==o.xq && yq==o.yq; }
};

struct VKeyHash {
    size_t operator()(const VKey& k) const {
        return std::hash<long long>()(k.xq * 1315423911LL ^ k.yq * 2654435761LL);
    }
};

static VKey keyOf(const Point& p){ return {q(p.x), q(p.y)}; }

static bool pointOnSegment(const Point& p, const Point& a, const Point& b) {
    Point ap = p - a;
    Point ab = b - a;
    if (std::fabs(cross(ap, ab)) > 1e-8) return false;
    double t = dot(ap, ab);
    if (t < -1e-8) return false;
    double ab2 = dot(ab, ab);
    if (t - ab2 > 1e-8) return false;
    return true;
}

static int windingNumber(const Point& p, const Contour& c) {
    int wn = 0;
    int n = (int)c.size();
    if (n < 2) return 0;

    for (int i=0;i<n;i++){
        Point a = c[i];
        Point b = c[(i+1)%n];

        if (pointOnSegment(p, a, b)) return 1;

        if (a.y <= p.y) {
            if (b.y > p.y && cross(b-a, p-a) > EPS) ++wn;
        } else {
            if (b.y <= p.y && cross(b-a, p-a) < -EPS) --wn;
        }
    }
    return wn;
}

static bool insideNonZero(const Point& p, const Polygon& poly) {
    int sum = 0;
    for (const auto& c : poly) {
        if (c.size() < 3) continue;
        int wn = windingNumber(p, c);
        if (wn == 1 && std::any_of(c.begin(), c.end(), [&](const Point& v){
                return std::fabs(v.x - p.x) < 1e-10 && std::fabs(v.y - p.y) < 1e-10;
            })) return true;
        sum += wn;
    }
    return sum != 0;
}

struct Seg {
    Point a, b;
};

static void addCutsForPair(
    const Seg& S1, const Seg& S2,
    std::vector<double>& cuts1, std::vector<double>& cuts2)
{
    Point a = S1.a, b = S1.b, c = S2.a, d = S2.b;
    Point r = b - a;
    Point s = d - c;

    double rxs = cross(r, s);
    double qpxr = cross(c - a, r);

    double rr = dot(r, r);
    double ss = dot(s, s);

    if (std::fabs(rxs) < EPS) {
        if (std::fabs(qpxr) < EPS) {
            if (rr < EPS || ss < EPS) return;

            double tc = dot(c - a, r) / rr;
            double td = dot(d - a, r) / rr;
            if (tc > td) std::swap(tc, td);

            double lo = std::max(0.0, tc);
            double hi = std::min(1.0, td);
            if (hi + EPS < lo) return;

            double tA0 = lo;
            double tA1 = hi;
            cuts1.push_back(tA0);
            cuts1.push_back(tA1);

            Point p0 = a + r * tA0;
            Point p1 = a + r * tA1;

            double u0 = dot(p0 - c, s) / ss;
            double u1 = dot(p1 - c, s) / ss;
            cuts2.push_back(std::clamp(u0, 0.0, 1.0));
            cuts2.push_back(std::clamp(u1, 0.0, 1.0));
            return;
        }
        return;
    }

    double t = cross(c - a, s) / rxs;
    double u = cross(c - a, r) / rxs;

    if (t >= -EPS && t <= 1.0 + EPS && u >= -EPS && u <= 1.0 + EPS) {
        cuts1.push_back(std::clamp(t, 0.0, 1.0));
        cuts2.push_back(std::clamp(u, 0.0, 1.0));
    }
}

struct EdgePiece {
    int u=-1, v=-1;
    Point a, b;
};

struct HalfEdge {
    int from=-1, to=-1;
    int rev=-1;
    bool keep=false;
    double ang=0.0;
};

static void addVertex(std::unordered_map<VKey,int,VKeyHash>& mp, std::vector<Point>& verts, const Point& p, int& idx) {
    VKey k = keyOf(p);
    auto it = mp.find(k);
    if (it != mp.end()) { idx = it->second; return; }
    idx = (int)verts.size();
    verts.push_back(p);
    mp.emplace(k, idx);
}

static Polygon extractCycles(
    const std::vector<Point>& verts,
    std::vector<HalfEdge>& hes,
    const std::vector<std::vector<int>>& outByV)
{
    Polygon res;
    std::vector<char> used(hes.size(), 0);

    auto pickNext = [&](int incomingHe)->int{
        int v = hes[incomingHe].to;
        const auto& outs = outByV[v];
        if (outs.empty()) return -1;

        double inAng = hes[incomingHe].ang;
        int best = -1;
        double bestDelta = 1e100;

        for (int he : outs) {
            if (!hes[he].keep) continue;
            double d = hes[he].ang - (inAng + M_PI);
            while (d <= -M_PI) d += 2*M_PI;
            while (d >  M_PI) d -= 2*M_PI;
            double cw = -d;
            if (cw < 0) cw += 2*M_PI;
            if (cw < bestDelta) { bestDelta = cw; best = he; }
        }
        return best;
    };

    for (int i=0;i<(int)hes.size();i++){
        if (!hes[i].keep || used[i]) continue;

        Contour c;
        int start = i;
        int cur = i;

        while (true) {
            if (used[cur]) break;
            used[cur] = 1;
            c.push_back(verts[hes[cur].from]);
            int nxt = pickNext(cur);
            if (nxt < 0) break;
            cur = nxt;
            if (cur == start) break;
        }

        if (c.size() >= 3) res.push_back(std::move(c));
    }

    return res;
}

static bool inResult(bool inA, bool inB, BoolOp op) {
    if (op == BoolOp::Union) return inA || inB;
    if (op == BoolOp::Intersection) return inA && inB;
    return inA && !inB;
}

static void cleanup(Polygon& P) {
    for (auto& c : P) {
        if (c.empty()) continue;
        std::vector<Point> r;
        r.reserve(c.size());
        for (auto& p : c) {
            if (r.empty() || std::fabs(r.back().x - p.x) > 1e-10 || std::fabs(r.back().y - p.y) > 1e-10)
                r.push_back(p);
        }
        if (r.size() >= 2) {
            if (std::fabs(r.front().x - r.back().x) < 1e-10 && std::fabs(r.front().y - r.back().y) < 1e-10)
                r.pop_back();
        }
        c = std::move(r);
    }
}

} // namespace

Polygon booleanOp(const Polygon& A, const Polygon& B, BoolOp op)
{
    std::vector<Seg> segs;
    for (const auto& c : A) {
        int n = (int)c.size();
        if (n < 2) continue;
        for (int i=0;i<n;i++){
            Point p = c[i];
            Point q = c[(i+1)%n];
            if (norm2(q-p) < EPS*EPS) continue;
            segs.push_back({p,q});
        }
    }
    for (const auto& c : B) {
        int n = (int)c.size();
        if (n < 2) continue;
        for (int i=0;i<n;i++){
            Point p = c[i];
            Point q = c[(i+1)%n];
            if (norm2(q-p) < EPS*EPS) continue;
            segs.push_back({p,q});
        }
    }

    int m = (int)segs.size();
    if (m == 0) return {};

    std::vector<std::vector<double>> cuts(m);
    for (int i=0;i<m;i++) cuts[i] = {0.0, 1.0};

    for (int i=0;i<m;i++){
        for (int j=i+1;j<m;j++){
            addCutsForPair(segs[i], segs[j], cuts[i], cuts[j]);
        }
    }

    std::unordered_map<VKey,int,VKeyHash> vmap;
    std::vector<Point> verts;
    std::vector<EdgePiece> pieces;

    for (int idx=0; idx<m; ++idx){
        auto& ts = cuts[idx];
        std::sort(ts.begin(), ts.end());
        ts.erase(std::unique(ts.begin(), ts.end(), [](double a,double b){ return std::fabs(a-b) < 1e-10; }), ts.end());

        Point a = segs[idx].a;
        Point b = segs[idx].b;
        Point ab = b - a;

        for (int k=0;k+1<(int)ts.size();k++){
            double t0 = ts[k], t1 = ts[k+1];
            if (t1 - t0 < 1e-10) continue;
            Point p0 = a + ab * t0;
            Point p1 = a + ab * t1;
            if (norm2(p1-p0) < EPS*EPS) continue;

            int u=-1,v=-1;
            addVertex(vmap, verts, p0, u);
            addVertex(vmap, verts, p1, v);
            if (u == v) continue;
            pieces.push_back({u,v,p0,p1});
        }
    }

    std::vector<HalfEdge> hes;
    hes.reserve(pieces.size()*2);

    for (const auto& e : pieces){
        int id0 = (int)hes.size();
        int id1 = id0 + 1;
        Point v0 = verts[e.u];
        Point v1 = verts[e.v];
        Point d0 = v1 - v0;
        Point d1 = v0 - v1;
        hes.push_back({e.u, e.v, id1, false, angleOf(d0)});
        hes.push_back({e.v, e.u, id0, false, angleOf(d1)});
    }

    std::vector<std::vector<int>> outByV(verts.size());
    for (int i=0;i<(int)hes.size();i++) outByV[hes[i].from].push_back(i);
    for (auto& outs : outByV){
        std::sort(outs.begin(), outs.end(), [&](int a, int b){
            return hes[a].ang < hes[b].ang;
        });
    }

    for (int i=0;i<(int)hes.size();i++){
        const auto& he = hes[i];
        Point p0 = verts[he.from];
        Point p1 = verts[he.to];
        Point mid = (p0 + p1) * 0.5;
        Point n = leftNormal(p1 - p0);

        Point probeL = mid + n * 1e-6;
        Point probeR = mid - n * 1e-6;

        bool inAL = insideNonZero(probeL, A);
        bool inBL = insideNonZero(probeL, B);
        bool inAR = insideNonZero(probeR, A);
        bool inBR = insideNonZero(probeR, B);

        bool resL = inResult(inAL, inBL, op);
        bool resR = inResult(inAR, inBR, op);

        hes[i].keep = (resL && !resR);
    }

    Polygon out = extractCycles(verts, hes, outByV);
    cleanup(out);
    return out;
}
