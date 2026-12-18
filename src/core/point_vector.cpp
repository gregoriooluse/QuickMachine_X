// QuickMachine-X
// Port of PointVector from original Quick Machine (Michael Janes / Dakota Power)
// Licensed under GPL v3

#include "qmx/core/point_vector.hpp"

#include <cmath>
#include <sstream>

namespace qmx {

namespace {
constexpr double kEpsilon = 1e-9;
}

PointVector::PointVector(double x, double y) : x_(x), y_(y) {}

PointVector::PointVector(double magnitude, const Angle& direction)
    : x_(magnitude * std::cos(direction.angleInRadians())),
      y_(magnitude * std::sin(direction.angleInRadians())) {}

Angle PointVector::direction() const {
    Angle a;
    a.setAngleInRadians(std::atan2(y_, x_));
    return a;
}

double PointVector::magnitude() const {
    return std::sqrt(x_ * x_ + y_ * y_);
}

void PointVector::setMagnitude(double magnitude) {
    Angle dir = direction();
    x_ = magnitude * std::cos(dir.angleInRadians());
    y_ = magnitude * std::sin(dir.angleInRadians());
}

PointVector PointVector::toSpace(const PointVector& transformTo, const PointVector& toTransform) {
    PointVector orthogonal(-transformTo.y(), transformTo.x());

    return PointVector(
        transformTo.x() * toTransform.x() + orthogonal.x() * toTransform.y(),
        transformTo.y() * toTransform.x() + orthogonal.y() * toTransform.y()
    );
}

double PointVector::distance(const PointVector& left, const PointVector& right) {
    return (left - right).magnitude();
}

double PointVector::innerProduct(const PointVector& left, const PointVector& right) {
    return left * right;
}

double PointVector::crossProduct(const PointVector& left, const PointVector& right) {
    return left.x() * right.y() - left.y() * right.x();
}

std::string PointVector::save() const {
    std::ostringstream oss;
    oss << x_ << " " << y_;
    return oss.str();
}

PointVector PointVector::operator+(const PointVector& other) const {
    return PointVector(x_ + other.x_, y_ + other.y_);
}

PointVector PointVector::operator-(const PointVector& other) const {
    return PointVector(x_ - other.x_, y_ - other.y_);
}

PointVector PointVector::operator+(const Angle& angle) const {
    return PointVector(magnitude(), direction() + angle);
}

PointVector PointVector::operator-(const Angle& angle) const {
    return PointVector(magnitude(), direction() - angle);
}

double PointVector::operator*(const PointVector& other) const {
    return x_ * other.x_ + y_ * other.y_;
}

PointVector PointVector::operator*(double scalar) const {
    return PointVector(x_ * scalar, y_ * scalar);
}

PointVector PointVector::operator/(double scalar) const {
    return PointVector(x_ / scalar, y_ / scalar);
}

PointVector operator*(double scalar, const PointVector& pv) {
    return pv * scalar;
}

bool PointVector::operator==(const PointVector& other) const {
    return std::abs(x_ - other.x_) < kEpsilon && std::abs(y_ - other.y_) < kEpsilon;
}

bool PointVector::operator!=(const PointVector& other) const {
    return !(*this == other);
}

}  // namespace qmx
