#include "task12.h"
#include <cmath>
#include <algorithm>

double minPairDistance12(const std::vector<Point>& poly) {
    if (poly.size() < 2) return 0.0;
    double dmin = std::numeric_limits<double>::max();
    for (size_t i=0;i<poly.size();++i) {
        for (size_t j=i+1;j<poly.size();++j) {
            double dx = poly[i].x - poly[j].x;
            double dy = poly[i].y - poly[j].y;
            dmin = std::min(dmin, dx*dx + dy*dy);
        }
    }
    return std::sqrt(dmin);
}

PointPos12 classifyPointVsPolygon12(
    const std::vector<Point>& poly,
    const Point& query,
    double eps
    ) {
    // простой пример: точка внутри, снаружи или на границе
    // Реализуй по своему алгоритму
    return PointPos12::Outside;
}
