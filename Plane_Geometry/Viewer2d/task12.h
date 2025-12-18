#pragma once
#include <vector>
#include "point.h"

enum class PointPos12 { Inside, Outside, OnBoundary };

// минимальное расстояние между вершинами полигона
double minPairDistance12(const std::vector<Point>& poly);

// проверка положения точки относительно полигона
PointPos12 classifyPointVsPolygon12(
    const std::vector<Point>& poly,
    const Point& query,
    double eps
    );
