// QuickMachine-X
// Port of FemmMaterial from original Quick Machine (Michael Janes / Dakota Power)
// Licensed under GPL v3
//
// Status: Implemented (core data + loading interface)
// Notes:
// - Original naming preserved (except StrandDia → wireStrandDia)
// - LamStrandType enum kept close to original
// - Depends on Angle and Point

#pragma once

#include "qmx/core/angle.hpp"
#include "qmx/core/point.hpp"

#include <string>
#include <vector>

namespace qmx {

enum class LamStrandType {
    Non = 0,
    LaminatedInPlane,
    LaminatedParallelToX,
    LaminatedParallelToY,
    MagnetWire,
    StrandedWire,
    LitzWire,
    SquareWire
};

class Material {
public:
    Material() = default;

    bool loadFromFile(const std::string& filePath);
    bool loadFromLines(const std::vector<std::string>& lines);

    // Data members (original naming)
    std::string fileName;
    std::string name;
    int index = 0;
    bool linearBH = true;

    double relPermeabilityHorz = 1.0;
    double relPermeabilityVert = 1.0;

    Angle hysteresisLagHorz;
    Angle hysteresisLagVert;
    Angle hysteresisLagMax;

    double magCoercivity = 0.0;
    double electricalConductivity = 0.0;
    double sourceCurrentDensityReal = 0.0;
    double sourceCurrentDensityImag = 0.0;

    LamStrandType lamStrand = LamStrandType::Non;
    double lamThickness = 0.0;
    double lamFillFactor = 1.0;
    int numStrands = 1;
    double wireStrandDia = 0.0;

    std::vector<Point> bhPoints;

private:
    bool parseLine(const std::string& line);
};

}  // namespace qmx
