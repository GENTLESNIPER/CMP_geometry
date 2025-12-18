#pragma once
#include <vector>
#include "point.h"

enum class PointPos12 {
    Outside,
    Inside,
    OnBoundary,
    NearBoundary
};

double minPairDistance12(const std::vector<Point>& poly);
double distancePointToSegment12(const Point& p, const Point& a, const Point& b);

PointPos12 classifyPointVsPolygon12(const std::vector<Point>& poly,
                                    const Point& q,
                                    double delta);
