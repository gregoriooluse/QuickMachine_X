// QuickMachine-X
// Port of Angle from original Quick Machine (Michael Janes / Dakota Power)
// Licensed under GPL v3
//
// Status: Implemented (core)
// Notes:
// - Uses double instead of float
// - Comparison operators (<, >) deferred until PointVector is available
// - Normalizes to [0, 2π) on every assignment

#pragma once

#include <string>

namespace qmx {

class Angle {
public:
    Angle() = default;
    explicit Angle(double radians);

    static const Angle Zero;
    static const Angle Pi;

    double angleInRadians() const;
    void setAngleInRadians(double radians);

    double angleInDegrees() const;
    void setAngleInDegrees(double degrees);

    int compareTo(const Angle& other) const;

    static Angle diff(const Angle& left, const Angle& right);

    std::string toString() const;

    // Operators
    Angle operator+(const Angle& other) const;
    Angle operator-(const Angle& other) const;
    Angle operator-() const;

    Angle operator*(double scalar) const;
    Angle operator/(double scalar) const;

    friend Angle operator*(double scalar, const Angle& angle);

    bool operator==(const Angle& other) const;
    bool operator!=(const Angle& other) const;

    // Note: operator< and operator> are deferred until PointVector is implemented

private:
    void normalize();

    double angle_ = 0.0;  // radians, always in [0, 2π)
};

}  // namespace qmx
