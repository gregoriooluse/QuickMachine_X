// QuickMachine-X
// Port of PointVector from original Quick Machine (Michael Janes / Dakota Power)
// Licensed under GPL v3
//
// Status: Implemented
// Notes:
// - Stores x/y as double directly
// - crossProduct available for future Angle comparison operators

#pragma once

#include "qmx/core/angle.hpp"

#include <string>

namespace qmx {

class PointVector {
public:
    PointVector() = default;
    PointVector(double x, double y);
    PointVector(double magnitude, const Angle& direction);

    double x() const { return x_; }
    double y() const { return y_; }
    void setX(double x) { x_ = x; }
    void setY(double y) { y_ = y; }

    Angle direction() const;
    double magnitude() const;
    void setMagnitude(double magnitude);

    static PointVector toSpace(const PointVector& transformTo, const PointVector& toTransform);

    static double distance(const PointVector& left, const PointVector& right);
    static double innerProduct(const PointVector& left, const PointVector& right);
    static double crossProduct(const PointVector& left, const PointVector& right);

    std::string save() const;

    // Operators
    PointVector operator+(const PointVector& other) const;
    PointVector operator-(const PointVector& other) const;
    PointVector operator+(const Angle& angle) const;
    PointVector operator-(const Angle& angle) const;

    double operator*(const PointVector& other) const;  // dot product
    PointVector operator*(double scalar) const;
    PointVector operator/(double scalar) const;

    friend PointVector operator*(double scalar, const PointVector& pv);

    bool operator==(const PointVector& other) const;
    bool operator!=(const PointVector& other) const;

private:
    double x_ = 0.0;
    double y_ = 0.0;
};

}  // namespace qmx