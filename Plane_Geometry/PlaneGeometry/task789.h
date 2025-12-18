#pragma once
#include <vector>

struct Task789Point {
    double x;
    double y;
};

std::vector<Task789Point> task789ConvexHull(std::vector<Task789Point> pts);

std::vector<Task789Point> task789IntersectionConvex(
    const std::vector<Task789Point>& a,
    const std::vector<Task789Point>& b);

std::vector<Task789Point> task789UnionApprox(
    const std::vector<Task789Point>& a,
    const std::vector<Task789Point>& b);

std::vector<Task789Point> task789DifferenceApprox(
    const std::vector<Task789Point>& a,
    const std::vector<Task789Point>& b);
