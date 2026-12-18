# Porting Notes: PointVector → PointVector

This document records the design mapping from the original C# `PointVector` struct to the C++ `PointVector` class in QuickMachine-X.

## Design Decisions

- Use `double` for coordinates (consistent with `Angle`).
- Store `x_` and `y_` directly instead of wrapping a `PointF`.
- Once this class is implemented, the deferred `<` and `>` operators on `Angle` can be completed using `crossProduct`.

## Field Mapping

| Original C# (`PointVector`)      | C++ (`PointVector`)                | Type / Notes                                      |
|----------------------------------|------------------------------------|---------------------------------------------------|
| `_point` (private `PointF`)      | `x_`, `y_`                         | `double`                                          |
| `X`                              | `x`                                | `double`                                          |
| `Y`                              | `y`                                | `double`                                          |
| `Direction`                      | `direction`                        | `Angle` (computed)                                |
| `Magnitude`                      | `magnitude`                        | `double` (computed, settable)                     |
| `Point`                          | *(removed)*                        | Use `x` / `y` directly                            |

## Constructor Mapping

| Original C#                      | C++                                |
|----------------------------------|------------------------------------|
| `PointVector(PointF)`            | *(removed)*                        |
| `PointVector(float x, float y)`  | `PointVector(double x, double y)`  |
| `PointVector(double mag, Angle)` | `PointVector(double mag, const Angle&)` |

## Method / Operator Mapping

| Original C#                      | C++                                | Notes                                             |
|----------------------------------|------------------------------------|---------------------------------------------------|
| `ToSpace(...)`                   | `static PointVector toSpace(...)`  |                                                   |
| `operator -` (point - point)     | `operator-`                        |                                                   |
| `operator -` (point - angle)     | `operator-`                        | Rotation                                          |
| `operator +` (point + point)     | `operator+`                        |                                                   |
| `operator +` (point + angle)     | `operator+`                        | Rotation                                          |
| `operator *` (dot product)       | `operator*`                        | Returns `double`                                  |
| `operator *` / `/` (scaling)     | `operator*` / `operator/`          |                                                   |
| `operator ==` / `!=`             | `operator==` / `operator!=`        | Epsilon comparison                                |
| `Distance(...)`                  | `static double distance(...)`      |                                                   |
| `InnerProduct(...)`              | `static double innerProduct(...)`  |                                                   |
| `CrossProduct(...)`              | `static double crossProduct(...)`  | Used later by `Angle` comparison operators        |
| `Save()`                         | `std::string save() const`         |                                                   |

## Dependencies

- `Angle`
- `Constants::EPSILON`

## Status

Design approved. Ready for implementation.  
Implementing this class unblocks the deferred comparison operators on `Angle`.
