// QuickMachine-X
// Port of FemmPoint from original Quick Machine (Michael Janes / Dakota Power)
// Licensed under GPL v3
//
// Status: Implemented (core)
// Notes:
// - Depends on PointVector
// - UI-related members (DataRow, SelectPath, Transform) deferred
// - Original naming preserved

#pragma once

#include "qmx/core/point_vector.hpp"
#include "qmx/core/angle.hpp"

#include <string>

namespace qmx {

class FemmPoint {
public:
    FemmPoint() = default;
    FemmPoint(const PointVector& point, int indexLocal);
    FemmPoint(const PointVector& point, int indexLocal, bool isShared);
    explicit FemmPoint(int indexLocal);

    // Data
    PointVector pointVector;
    int indexLocal = 0;
    int index = 0;
    int group = 0;
    int nodeBoundry = 0;
    bool isConnect = false;

    // Convenience
    double x() const { return pointVector.x(); }
    double y() const { return pointVector.y(); }
    void setX(double x) { pointVector.setX(x); }
    void setY(double y) { pointVector.setY(y); }

    // Core methods
    void addAngle(const Angle& angle);
    bool movePoint(const PointVector& point);
    PointVector symmetricPoint(const Angle& center) const;

    std::string toString() const;
    std::string save() const;

    bool operator==(const FemmPoint& other) const;
    bool operator!=(const FemmPoint& other) const;

private:
    // UI methods deferred:
    // DataRow, SelectPath, Transform
};

}  // namespace qmx
