// QuickMachine-X
// Lightweight point type for BH curve data
// Licensed under GPL v3
//
// Status: Implemented
// Notes:
// - Intentionally minimal; distinct from PointVector
// - Used by Material::bhPoints

#pragma once

namespace qmx {

struct Point {
    double x = 0.0;
    double y = 0.0;

    Point() = default;
    Point(double x_, double y_) : x(x_), y(y_) {}
};

}  // namespace qmx
