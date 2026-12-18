# Porting Notes: FemmBlock → FemmBlock

## Design Decisions

- Keep original naming.
- Use `Point` (or `PointVector`) for location.
- Reference `Material` by index or shared pointer.

## Field Mapping

| Original C# (`FemmBlock`)        | C++ (`FemmBlock`)                  | Type / Notes                          |
|----------------------------------|------------------------------------|---------------------------------------|
| `Point`                          | `point`                            | `Point` (Y is negated on construction in original) |
| `Material`                       | `material`                         | `Material*` or index                  |
| `MeshSize`                       | `meshSize`                         | `double`                              |
| `Group`                          | `group`                            | `int` / enum                          |
| `MagDirection`                   | `magDirection`                     | `double`                              |
| `Turns`                          | `turns`                            | `int`                                 |
| `External`                       | `external`                         | `bool`                                |
| `Circuit`                        | `circuit`                          | `int`                                 |

## Method Mapping

| Original C#                      | C++                                |
|----------------------------------|------------------------------------|
| `ToString()`                     | `std::string toString() const`     |

## Status

Design approved.
