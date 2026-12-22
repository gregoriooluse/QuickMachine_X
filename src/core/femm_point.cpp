// QuickMachine-X
// Port of FemmPoint from original Quick Machine (Michael Janes / Dakota Power)
// Licensed under GPL v3
//
// Status: Implemented (core)
// Notes:
// - SymmetricPoint and export methods ported
// - UI interaction deferred

#include "qmx/core/femm_point.hpp"

#include <sstream>

namespace qmx {

FemmPoint::FemmPoint(const PointVector& point, int indexLocal_)
    : pointVector(point), indexLocal(indexLocal_) {}

FemmPoint::FemmPoint(const PointVector& point, int indexLocal_, bool isShared)
    : pointVector(point), indexLocal(indexLocal_), isConnect(isShared) {}

FemmPoint::FemmPoint(int indexLocal_)
    : pointVector(0.0, 0.0), indexLocal(indexLocal_) {}

void FemmPoint::addAngle(const Angle& angle) {
    pointVector = pointVector + angle;
}

bool FemmPoint::movePoint(const PointVector& point) {
    pointVector = point;
    return true;
}

PointVector FemmPoint::symmetricPoint(const Angle& center) const {
    PointVector sym = pointVector;
    Angle dir = sym.direction();

    // Temporary implementation until Angle's < operator is added
    double dirRad = dir.angleInRadians();
    double centerRad = center.angleInRadians();

    if (dirRad < centerRad) {
        Angle diff = dir - center;
        sym = sym - (diff * 2.0);
    } else {
        Angle diff = center - dir;
        sym = sym + (diff * 2.0);
    }
    return sym;
}

std::string FemmPoint::toString() const {
    std::ostringstream oss;
    oss << pointVector.x() << '\t'
        << -pointVector.y() << '\t'
        << group << '\t'
        << nodeBoundry;
    return oss.str();
}

std::string FemmPoint::save() const {
    std::ostringstream oss;
    oss << group << " " << isConnect << " " << nodeBoundry << " "
        << pointVector.save() << " " << indexLocal << " " << index;
    return oss.str();
}

bool FemmPoint::operator==(const FemmPoint& other) const {
    return pointVector == other.pointVector;
}

bool FemmPoint::operator!=(const FemmPoint& other) const {
    return !(*this == other);
}

}  // namespace qmx
