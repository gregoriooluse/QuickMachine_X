// QuickMachine-X
// Licensed under GPL v3

#pragma once

namespace qmx {

struct Point {
    double x = 0.0;
    double y = 0.0;

    Point() = default;
    Point(double x_, double y_) : x(x_), y(y_) {}
};

}  // namespace qmx
