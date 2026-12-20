// QuickMachine-X
// Port of FemmCircuit from original Quick Machine (Michael Janes / Dakota Power)
// Licensed under GPL v3
//
// Status: Implemented
// Notes:
// - Original naming preserved
// - toString produces FEMM circuit XML-style block

#pragma once

#include <string>

namespace qmx {

class FemmCircuit {
public:
    FemmCircuit() = default;
    FemmCircuit(bool isSeries, double amps, int index, const std::string& name);

    bool isSeries = true;
    double ampRe = 0.0;
    double ampIm = 0.0;
    std::string name;
    int index = 0;

    std::string toString() const;
};

}  // namespace qmx
