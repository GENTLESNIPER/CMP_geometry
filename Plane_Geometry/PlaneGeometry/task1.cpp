#include "task1.h"
#include <cmath>

namespace {
int sign(double x, double eps = 1e-9)
{
    if (x > eps)  return 1;
    if (x < -eps) return -1;
    return 0;
}
}

int pointRelativeToSegment(const Point& A, const Point& B, const Point& P)
{
    double ABx = B.x - A.x;
    double ABy = B.y - A.y;
    double APx = P.x - A.x;
    double APy = P.y - A.y;

    double cross = ABx * APy - ABy * APx;
    int s = sign(cross);

    if (s == 0) return -1;  // на прямой (включая отрезок) -> -1
    if (s == 1) return 1;   // слева
    return -1;              // справа
}
