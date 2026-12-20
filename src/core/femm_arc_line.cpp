// QuickMachine-X
// Port of FemmArcLine from original Quick Machine (Michael Janes / Dakota Power)
// Licensed under GPL v3
//
// Status: Implemented (core)
// Notes:
// - Geometric calculations ported
// - UI Path / SelectPath deferred

#include "qmx/core/femm_arc_line.hpp"

#include <sstream>
#include <cmath>

namespace qmx {

FemmArcLine::FemmArcLine(FemmPoint* start, FemmPoint* end, const Angle& arc)
    : startPoint(start), endPoint(end), arcAngle(arc) {
    maxSegmentAngle.setAngleInDegrees(2.5);
}

FemmArcLine::FemmArcLine(FemmPoint* start, FemmPoint* end, const Angle& arc, bool neg)
    : startPoint(start), endPoint(end), arcAngle(arc), negAngle(neg) {
    maxSegmentAngle.setAngleInDegrees(2.5);
}

FemmArcLine::FemmArcLine(FemmPoint* start, FemmPoint* end)
    : startPoint(start), endPoint(end) {
    maxSegmentAngle.setAngleInDegrees(2.5);
    arcAngle = Angle::Zero;
}

FemmArcLine::FemmArcLine(FemmPoint* start, FemmPoint* end, bool neg)
    : startPoint(start), endPoint(end), negAngle(neg) {
    maxSegmentAngle.setAngleInDegrees(2.5);
    if (start && end) {
        arcAngle = Angle::diff(start->pointVector.direction(), end->pointVector.direction());
    }
}

bool FemmArcLine::isLine() const {
    return arcAngle.angleInDegrees() < 1.0;
}

double FemmArcLine::angleDouble() const {
    return negAngle ? -arcAngle.angleInDegrees() : arcAngle.angleInDegrees();
}

void FemmArcLine::setAngleDouble(double degrees) {
    negAngle = degrees < 0.0;
    arcAngle.setAngleInDegrees(std::abs(degrees));
}

PointVector FemmArcLine::midPoint() const {
    if (!startPoint || !endPoint) return {};

    if (isLine()) {
        return (startPoint->pointVector + endPoint->pointVector) / 2.0;
    }

    setCenter();
    PointVector start = startPoint->pointVector - center_;
    PointVector mid(radius_, start.direction() - (arcAngle / 2.0));
    if (negAngle) {
        mid = mid + arcAngle;
    }
    return mid + center_;
}

void FemmArcLine::setCenter() const {
    if (centerValid_ || isLine() || !startPoint || !endPoint) return;

    PointVector s = startPoint->pointVector;
    PointVector e = endPoint->pointVector;
    PointVector mid = (s + e) / 2.0;
    center_ = mid;
    radius_ = (s - center_).magnitude();
    centerValid_ = true;
}

std::string FemmArcLine::toString() const {
    std::ostringstream oss;
    if (!startPoint || !endPoint) return {};

    if (!negAngle) {
        oss << startPoint->index << '\t' << endPoint->index << '\t';
    } else {
        oss << endPoint->index << '\t' << startPoint->index << '\t';
    }

    if (isLine()) {
        oss << elementSize << '\t';
    } else {
        oss << arcAngle.angleInDegrees() << '\t'
            << maxSegmentAngle.angleInDegrees() << '\t';
    }
    oss << nodeBoundry << '\t'
        << (hideInPost ? 1 : 0) << '\t'
        << group;
    return oss.str();
}

bool FemmArcLine::operator==(const FemmArcLine& other) const {
    return startPoint == other.startPoint && endPoint == other.endPoint &&
           arcAngle == other.arcAngle && negAngle == other.negAngle;
}

}  // namespace qmx
