# Porting Notes: FemmArcLine → FemmArcLine

## Design Decisions

- Keep original naming.
- Support both arcs and lines (arc angle < 1° treated as line).
- UI drawing methods deferred.

## Field Mapping

| Original C# (`FemmArcLine`)      | C++ (`FemmArcLine`)                | Type / Notes                          |
|----------------------------------|------------------------------------|---------------------------------------|
| `StartPoint`                     | `startPoint`                       | `FemmPoint*` or reference             |
| `EndPoint`                       | `endPoint`                         | `FemmPoint*` or reference             |
| `ArcAngle`                       | `arcAngle`                         | `Angle`                               |
| `MaxSegmentAngle`                | `maxSegmentAngle`                  | `Angle`                               |
| `ElementSize`                    | `elementSize`                      | `double`                              |
| `NegAngle`                       | `negAngle`                         | `bool`                                |
| `HideInPost`                     | `hideInPost`                       | `bool`                                |
| `IsLine`                         | `isLine`                           | Computed property                     |
| `AngleDouble`                    | `angleDouble`                      | Signed degrees                        |
| `MidPoint`                       | `midPoint`                         | Computed `PointVector`                |

## Status

Design approved. Geometric calculations can be ported independently of the UI.
