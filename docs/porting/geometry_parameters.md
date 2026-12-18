# Porting Notes: Geometry Parameters

## Background

In the original C# code these values are stored as a static list of display strings in `Constants.PARAMETERS`.  
In QuickMachine-X they become strongly-typed members of a dedicated `GeometryParameters` class.

## Field Mapping

| Original C# (`Constants.PARAMETERS`) | C++ (`GeometryParameters`)     | Type     | Notes                          |
|--------------------------------------|--------------------------------|----------|--------------------------------|
| `"Number of Teeth"`                  | `numberOfTeeth`                | `int`    |                                |
| `"Stator Outer Radius"`              | `statorOuterRadius`            | `double` |                                |
| `"Stator Inner Radius"`              | `statorInnerRadius`            | `double` |                                |
| `"Height of Tooth"`                  | `heightOfTooth`                | `double` |                                |
| `"Height of Tooth Foot"`             | `heightOfToothFoot`            | `double` |                                |
| `"Width of Tooth"`                   | `widthOfTooth`                 | `double` |                                |
| `"Width of Tooth Tip"`               | `widthOfToothTip`              | `double` |                                |
| `"Stack Length"`                     | `stackLength`                  | `double` |                                |
| `"Air Gap"`                          | `airGap`                       | `double` |                                |
| `"Number of Lobes"`                  | `numberOfLobes`                | `int`    |                                |
| `"Rotor Outer Radius"`               | `rotorOuterRadius`             | `double` |                                |
| `"Rotor Inner Radius"`               | `rotorInnerRadius`             | `double` |                                |
| `"Width of Lobe"`                    | `widthOfLobe`                  | `double` |                                |
| `"Height of Lobe"`                   | `heightOfLobe`                 | `double` |                                |
| `"Speed"`                            | `speed`                        | `double` | Document unit (rpm or rad/s)   |
| `"Number of Turns"`                  | `numberOfTurns`                | `int`    |                                |
| `"Percent Slot Fill"`                | `percentSlotFill`              | `double` |                                |
| `"Width of Winding Wire"`            | `widthOfWindingWire`           | `double` |                                |

## Design Notes

- All linear dimensions should have their units documented once confirmed from original usage.
- This class is the primary input to the higher-level `Geometry` class that generates FEMM geometry.
- No string-based lookup is required in the C++ version.

## Status

Design approved. Ready for implementation.
