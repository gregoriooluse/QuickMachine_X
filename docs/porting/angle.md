# Porting Notes: Angle → Angle

This document records the design mapping from the original C# `Angle` struct to the C++ `Angle` class in QuickMachine-X.

## Design Decisions

- Use `double` instead of `float` for higher precision.
- Store the angle internally in radians, normalized to the range `[0, 2π)`.
- Defer the `<` and `>` comparison operators until the `PointVector` class is ported.  
  These operators are not required for the initial port of materials, geometry parameters, or basic angle arithmetic.

## Field Mapping

| Original C# (`Angle`)            | C++ (`Angle`)                      | Type / Notes                                      |
|----------------------------------|------------------------------------|---------------------------------------------------|
| `_angle` (private)               | `angle_`                           | `double` (radians, normalized 0–2π)               |
| `AngleValue` (private property)  | Internal setter logic              | Normalization on every assignment                 |
| `AngleInDegrees`                 | `angleInDegrees`                   | `double` getter/setter                            |
| `AngleInRadians`                 | `angleInRadians`                   | `double` getter/setter                            |
| `Zero` (static)                  | `Zero`                             | `static const Angle`                              |
| `Pi` (static)                    | `Pi`                               | `static const Angle`                              |

## Method / Operator Mapping

| Original C#                      | C++                                | Notes                                             |
|----------------------------------|------------------------------------|---------------------------------------------------|
| `CompareTo(Angle)`               | `int compareTo(const Angle&) const`|                                                   |
| `Diff(Angle, Angle)`             | `static Angle diff(const Angle&, const Angle&)` | Shortest difference ≤ 180°             |
| `operator /`                     | `operator/`                        | Scale by `double`                                 |
| `operator *`                     | `operator*`                        | Scale by `double`                                 |
| `operator +`                     | `operator+`                        |                                                   |
| `operator -` (binary & unary)    | `operator-`                        |                                                   |
| `operator ==` / `!=`             | `operator==` / `operator!=`        | Uses epsilon comparison                           |
| `ToString()`                     | `std::string toString() const`     | Returns degrees as string                         |
| `operator <` / `>`               | *(deferred)*                       | Implement after `PointVector` is available        |

## Dependencies

- `Constants::EPSILON` (for equality comparison)
- `PointVector` (only required later for the deferred `<` / `>` operators)

## Status

Design approved. Ready for implementation. Comparison operators will be added in a later step.
