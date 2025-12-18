#pragma once

#include <vector>

struct Task5Point
{
    double x;
    double y;
};

std::vector<Task5Point> computeConvexHull(std::vector<Task5Point> points);
