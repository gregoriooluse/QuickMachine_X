# Porting Notes: FemmCircuit → FemmCircuit

## Design Decisions

- Keep original naming.
- Simple data class used for FEMM circuit export.

## Field Mapping

| Original C# (`FemmCircuit`)      | C++ (`FemmCircuit`)                | Type / Notes                          |
|----------------------------------|------------------------------------|---------------------------------------|
| `IsSeries`                       | `isSeries`                         | `bool`                                |
| `AmpRe`                          | `ampRe`                            | `double`                              |
| `AmpIm`                          | `ampIm`                            | `double`                              |
| `Name`                           | `name`                             | `std::string`                         |
| `Index`                          | `index`                            | `int`                                 |

## Method Mapping

| Original C#                      | C++                                |
|----------------------------------|------------------------------------|
| `ToString()`                     | `std::string toString() const`     | FEMM XML-style circuit block         |

## Status

Design approved. Ready for implementation.
