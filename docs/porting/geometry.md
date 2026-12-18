# Porting Notes: Geometry

## Background

The original C# code constructs the full motor geometry (stator teeth, rotor lobes, windings, air gap, etc.) across multiple classes and methods, driven by the parameters in `Constants.PARAMETERS`.

In QuickMachine-X this responsibility is consolidated into a single `Geometry` class that owns the generation of all `FemmPoint`, `FemmArcLine`, `FemmBlock`, and `FemmCircuit` objects.

## Responsibilities

| Original behavior                        | C++ (`Geometry`) responsibility                  |
|------------------------------------------|--------------------------------------------------|
| Generate stator tooth geometry           | `generateStator()`                               |
| Generate rotor lobe geometry             | `generateRotor()`                                |
| Generate winding regions                 | `generateWindings()`                             |
| Assign materials and block labels        | `assignMaterials()`                              |
| Produce complete FEMM model              | `build()` or equivalent                          |

## Inputs

- `GeometryParameters`
- Material assignments (stator, rotor, windings, air)

## Outputs

- Collections of:
  - `FemmPoint`
  - `FemmArcLine`
  - `FemmBlock`
  - `FemmCircuit`

## Design Notes

- This is a higher-level orchestration class.
- It depends on all previously mapped types (`GeometryParameters`, `FemmPoint`, `FemmArcLine`, `FemmBlock`, `FemmCircuit`, `Material`, `Angle`, `PointVector`).
- Detailed tooth/lobe corner calculations (the original `StatorToothCorners`, `RotorLobeCorners`, etc.) will be implemented inside this class or in private helper methods.
- UI interaction is out of scope for the initial port.

## Status

Mapping complete at the architectural level.  
Detailed method-by-method mapping can be done during implementation as the original generation logic is examined.
