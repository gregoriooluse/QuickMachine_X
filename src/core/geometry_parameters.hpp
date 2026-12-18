// QuickMachine-X
// Port of geometry parameters from original Quick Machine (Michael Janes / Dakota Power)
// Licensed under GPL v3
//
// Status: Implemented
// Notes:
// - Strongly-typed replacement for the original string list in Constants.PARAMETERS
// - Units to be documented once confirmed

#pragma once

namespace qmx {

class GeometryParameters {
public:
    GeometryParameters() = default;

    // Stator
    int numberOfTeeth = 6;
    double statorOuterRadius = 0.0;
    double statorInnerRadius = 0.0;
    double heightOfTooth = 0.0;
    double heightOfToothFoot = 0.0;
    double widthOfTooth = 0.0;
    double widthOfToothTip = 0.0;

    // Rotor
    int numberOfLobes = 4;
    double rotorOuterRadius = 0.0;
    double rotorInnerRadius = 0.0;
    double widthOfLobe = 0.0;
    double heightOfLobe = 0.0;

    // General
    double stackLength = 0.0;
    double airGap = 0.0;
    double speed = 0.0;

    // Winding
    int numberOfTurns = 0;
    double percentSlotFill = 0.0;
    double widthOfWindingWire = 0.0;
};

}  // namespace qmx
