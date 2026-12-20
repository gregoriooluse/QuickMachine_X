// QuickMachine-X
// Port of FemmCircuit from original Quick Machine (Michael Janes / Dakota Power)
// Licensed under GPL v3
//
// Status: Implemented
// Notes:
// - Export format matches original ToString

#include "qmx/core/femm_circuit.hpp"

#include <sstream>

namespace qmx {

FemmCircuit::FemmCircuit(bool series, double amps, int idx, const std::string& n)
    : isSeries(series), ampRe(amps), name(n), index(idx) {}

std::string FemmCircuit::toString() const {
    std::ostringstream oss;
    oss << "  <BeginCircuit>\n"
        << "    <CircuitName> = \"" << name << "\"\n"
        << "    <TotalAmps_re> = " << ampRe << "\n"
        << "    <TotalAmps_im> = " << ampIm << "\n"
        << "    <CircuitType> = " << (isSeries ? 1 : 0) << "\n"
        << "  <EndCircuit>\n";
    return oss.str();
}

}  // namespace qmx
