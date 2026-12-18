# Porting Notes: Point (for BH Curves)

## Background

The original C# code does not define its own `Point` class.  
BH curve data is stored as `List<PointF>` using `System.Drawing.PointF`.

In QuickMachine-X we introduce a minimal, purpose-built `Point` type specifically for this use case.

## Design Decision

| Original C#                      | C++ (`Point`)                      | Notes                                      |
|----------------------------------|------------------------------------|--------------------------------------------|
| `PointF.X`                       | `x`                                | `double`                                   |
| `PointF.Y`                       | `y`                                | `double`                                   |
| `List<PointF>`                   | `std::vector<Point>`               | Stored in `Material::bhPoints`             |
| *(no dedicated class)*           | `struct Point`                     | Lightweight value type for (H, B) pairs    |

## Rationale

- `PointVector` is a richer type that includes magnitude, direction, operators, and geometric operations.
- BH curve points only need to store two coordinates.
- A separate, minimal `Point` avoids unnecessary coupling and keeps the material model simple.

## Proposed Definition

```cpp
struct Point {
    double x = 0.0;
    double y = 0.0;

    Point() = default;
    Point(double x_, double y_) : x(x_), y(y_) {}
};
