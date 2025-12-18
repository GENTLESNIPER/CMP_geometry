#pragma once
#include <vector>
#include "point.h"


using Contour = std::vector<Point>;
using Polygon = std::vector<Contour>;

enum class BoolOp { Union, Intersection, Difference };

Polygon booleanOp(const Polygon& A, const Polygon& B, BoolOp op);
