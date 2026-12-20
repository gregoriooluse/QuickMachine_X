// QuickMachine-X
// Port of FemmArcLine from original Quick Machine (Michael Janes / Dakota Power)
// Licensed under GPL v3
//
// Status: Implemented (core)
// Notes:
// - Supports both arcs and lines
// - UI drawing methods deferred
// - Original naming preserved

#pragma once

#include "qmx/core/femm_point.hpp"
#include "qmx/core/angle.hpp"

#include <string>

namespace qmx {

class FemmArcLine {
public:
    FemmArcLine() = default;
    FemmArcLine(FemmPoint* start, FemmPoint* end, const Angle& arc);
    FemmArcLine(FemmPoint* start, FemmPoint* end, const Angle& arc, bool negAngle);
    FemmArcLine(FemmPoint* start, FemmPoint* end);  // line
    FemmArcLine(FemmPoint* start, FemmPoint* end, bool negAngle);

    // Data
    FemmPoint* startPoint = nullptr;
    FemmPoint* endPoint = nullptr;
    Angle arcAngle;
    Angle maxSegmentAngle;
    double elementSize = -1.0;
    bool negAngle = false;
    bool hideInPost = false;
    int group = 0;
    int nodeBoundry = 0;

    // Computed
    bool isLine() const;
    double angleDouble() const;
    void setAngleDouble(double degrees);
    PointVector midPoint() const;

    std::string toString() const;

    bool operator==(const FemmArcLine& other) const;

private:
    void setCenter() const;
    mutable PointVector center_;
    mutable double radius_ = 0.0;
    mutable bool centerValid_ = false;
};

}  // namespace qmx
