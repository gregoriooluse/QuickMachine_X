# Porting Notes: FemmPoint → FemmPoint

## Design Decisions

- Keep original naming.
- Depend on `PointVector` for the geometric location.
- UI-related members (`DataRow`, `SelectPath`, `GraphicsPath`) are deferred until the UI layer is designed.

## Field Mapping

| Original C# (`FemmPoint`)        | C++ (`FemmPoint`)                  | Type / Notes                          |
|----------------------------------|------------------------------------|---------------------------------------|
| `PointVector`                    | `pointVector`                      | `PointVector`                         |
| `IndexLocal`                     | `indexLocal`                       | `int`                                 |
| `Index`                          | `index`                            | `int`                                 |
| `Group`                          | `group`                            | `int`                                 |
| `NodeBoundry`                    | `nodeBoundry`                      | `int`                                 |
| `IsConnect`                      | `isConnect`                        | `bool`                                |
| `X` / `Y`                        | `x` / `y`                          | Convenience accessors via `pointVector` |

## Method Mapping (core)

| Original C#                      | C++                                | Notes                                 |
|----------------------------------|------------------------------------|---------------------------------------|
| `AddAngle(Angle)`                | `void addAngle(const Angle&)`      |                                       |
| `MovePoint(PointVector)`         | `bool movePoint(const PointVector&)` |                                     |
| `SymmetricPoint(Angle)`          | `PointVector symmetricPoint(const Angle&)` |                                 |
| `ToString()`                     | `std::string toString() const`     | FEMM export format                    |
| `Save()`                         | `std::string save() const`         |                                       |
| `Clone()`                        | Copy constructor / `clone()`       |                                       |

## Deferred (UI)

- `DataRow`
- `SelectPath`
- `Transform(Matrix)`

## Status

Design approved. Core data and export logic can be implemented now.
