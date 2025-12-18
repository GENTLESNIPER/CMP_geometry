#pragma once
#include <vector>
#include "point.h"

using Points = std::vector<Point>;

enum class PointPos {
    Outside,
    Inside,
    OnBoundary,
    NearBoundary
};

Points convexHull(Points pts);

double minPairDistance(const Points& pts);
double distancePointToSegment(const Point& p, const Point& a, const Point& b);

PointPos classifyPointVsConvexPolygon(const Points& hull, const Point& q, double delta);
