#pragma once

#include <vector>
#include <array>

struct Task6Point
{
    double x;
    double y;
};

std::vector<std::array<int, 3>> delaunayTriangulation(const std::vector<Task6Point>& points);
