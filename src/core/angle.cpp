// QuickMachine-X
// Port of Angle from original Quick Machine (Michael Janes / Dakota Power)
// Licensed under GPL v3

#include "qmx/core/angle.hpp"

#include <cmath>
#include <sstream>

namespace qmx {

namespace {
constexpr double kTwoPi = 2.0 * M_PI;
constexpr double kEpsilon = 1e-9;
}  // namespace

const Angle Angle::Zero{0.0};
const Angle Angle::Pi{M_PI};

Angle::Angle(double radians) : angle_(radians) {
    normalize();
}

double Angle::angleInRadians() const {
    return angle_;
}

void Angle::setAngleInRadians(double radians) {
    angle_ = radians;
    normalize();
}

double Angle::angleInDegrees() const {
    return angle_ * 180.0 / M_PI;
}

void Angle::setAngleInDegrees(double degrees) {
    angle_ = degrees * M_PI / 180.0;
    normalize();
}

void Angle::normalize() {
    if (std::isnan(angle_) || std::isinf(angle_)) {
        angle_ = 0.0;
        return;
    }

    while (angle_ >= kTwoPi) {
        angle_ -= kTwoPi;
    }
    while (angle_ < 0.0) {
        angle_ += kTwoPi;
    }
}

int Angle::compareTo(const Angle& other) const {
    if (*this == other) return 0;
    // Simple comparison using normalized difference until PointVector exists
    double diff = angle_ - other.angle_;
    while (diff > M_PI) diff -= kTwoPi;
    while (diff < -M_PI) diff += kTwoPi;
    return (diff < 0.0) ? -1 : 1;
}

Angle Angle::diff(const Angle& left, const Angle& right) {
    Angle result;
    result.setAngleInRadians(left.angleInRadians() - right.angleInRadians());

    if (result.angleInRadians() > M_PI) {
        result.setAngleInRadians(kTwoPi - result.angleInRadians());
    }
    return result;
}

std::string Angle::toString() const {
    std::ostringstream oss;
    oss << angleInDegrees();
    return oss.str();
}

Angle Angle::operator+(const Angle& other) const {
    return Angle(angle_ + other.angle_);
}

Angle Angle::operator-(const Angle& other) const {
    return Angle(angle_ - other.angle_);
}

Angle Angle::operator-() const {
    return Angle(-angle_);
}

Angle Angle::operator*(double scalar) const {
    return Angle(angle_ * scalar);
}

Angle Angle::operator/(double scalar) const {
    return Angle(angle_ / scalar);
}

Angle operator*(double scalar, const Angle& angle) {
    return angle * scalar;
}

bool Angle::operator==(const Angle& other) const {
    return std::abs(angle_ - other.angle_) < kEpsilon;
}

bool Angle::operator!=(const Angle& other) const {
    return !(*this == other);
}

}  // namespace qmx
