# Porting Notes: FemmMaterial → Material

This document records the design mapping from the original C# `FemmMaterial` class to the C++ `Material` class in QuickMachine-X.

## Naming Policy

- Preserve original C# names as closely as possible.
- Single explicit change: `StrandDia` → `wireStrandDia`.
- Enum typo `StraneddWire` corrected to `StrandedWire`.

## Field Mapping

| Original C# (`FemmMaterial`)     | C++ (`Material`)                   | Type                              |
|----------------------------------|------------------------------------|-----------------------------------|
| `FileName`                       | `fileName`                         | `std::string`                     |
| `Name`                           | `name`                             | `std::string`                     |
| `Index`                          | `index`                            | `int`                             |
| `LinearBH`                       | `linearBH`                         | `bool`                            |
| `RelPermeabilityHorz`            | `relPermeabilityHorz`              | `double`                          |
| `RelPermeabilityVert`            | `relPermeabilityVert`              | `double`                          |
| `HysteresisLagHorz`              | `hysteresisLagHorz`                | `Angle`                           |
| `HysteresisLagVert`              | `hysteresisLagVert`                | `Angle`                           |
| `HysteresisLagMax`               | `hysteresisLagMax`                 | `Angle`                           |
| `MagCoercivity`                  | `magCoercivity`                    | `double`                          |
| `ElectricalConductivity`         | `electricalConductivity`           | `double`                          |
| `SourceCurrentDensityReal`       | `sourceCurrentDensityReal`         | `double`                          |
| `SourceCurrentDensityImag`       | `sourceCurrentDensityImag`         | `double`                          |
| `LamStrand`                      | `lamStrand`                        | `LamStrandType`                   |
| `LamThickness`                   | `lamThickness`                     | `double`                          |
| `LamFillFactor`                  | `lamFillFactor`                    | `double`                          |
| `NumStrands`                     | `numStrands`                       | `int`                             |
| `StrandDia`                      | `wireStrandDia`                    | `double`                          |
| `BHPoints`                       | `bhPoints`                         | `std::vector<Point>`              |

## Method Mapping

| Original C#                      | C++                                |
|----------------------------------|------------------------------------|
| `CreateFromFile(string)`         | `bool loadFromFile(const std::string&)` |
| `CreateFromArray(string[])`      | `bool loadFromLines(const std::vector<std::string>&)` |

## Enum Mapping: `FemmMatrialLamStrand` → `LamStrandType`

| Original                         | C++                                |
|----------------------------------|------------------------------------|
| `Non`                            | `Non`                              |
| `LaminatedInPlane`               | `LaminatedInPlane`                 |
| `LaminatedParallelToX`           | `LaminatedParallelToX`             |
| `LaminatedParallelToY`           | `LaminatedParallelToY`             |
| `MagnetWire`                     | `MagnetWire`                       |
| `StraneddWire`                   | `StrandedWire`                     |
| `LitzWire`                       | `LitzWire`                         |
| `SquareWire`                     | `SquareWire`                       |

## Dependencies

- Requires `Angle` class (to be ported next).
- Requires a simple `Point` struct for BH curve points.

## Status

Design approved. Ready for implementation.
