// QuickMachine-X
// Port of FemmMaterial from original Quick Machine (Michael Janes / Dakota Power)
// Licensed under GPL v3
//
// Status: Implemented (parsing complete)
// Notes:
// - Full property and BH curve parsing ported from original CreateFromArray
// - Uses regex for numeric extraction (matches original approach)

#include "qmx/core/material.hpp"

#include <fstream>
#include <sstream>
#include <regex>
#include <algorithm>

namespace qmx {

namespace {
std::string extractQuoted(const std::string& line) {
    auto first = line.find('"');
    auto last = line.rfind('"');
    if (first != std::string::npos && last != std::string::npos && last > first) {
        return line.substr(first + 1, last - first - 1);
    }
    return {};
}

double extractDouble(const std::string& line) {
    static const std::regex re(R"([-+]?[0-9]*\.?[0-9]+(?:[eE][-+]?[0-9]+)?)");
    std::smatch match;
    if (std::regex_search(line, match, re)) {
        return std::stod(match.str());
    }
    return 0.0;
}

int extractInt(const std::string& line) {
    return static_cast<int>(extractDouble(line));
}
}  // namespace

bool Material::loadFromFile(const std::string& filePath) {
    fileName = filePath;
    std::ifstream file(filePath);
    if (!file.is_open()) {
        return false;
    }

    std::vector<std::string> lines;
    std::string line;
    while (std::getline(file, line)) {
        lines.push_back(line);
    }
    return loadFromLines(lines);
}

bool Material::loadFromLines(const std::vector<std::string>& lines) {
    for (size_t i = 0; i < lines.size(); ++i) {
        const auto& line = lines[i];
        if (line.empty() || line.find_first_not_of(" \t\r") == std::string::npos) {
            continue;
        }

        if (line.find("BlockName") != std::string::npos) {
            name = extractQuoted(line);
        } else if (line.find("Mu_x") != std::string::npos) {
            relPermeabilityHorz = extractDouble(line);
        } else if (line.find("Mu_y") != std::string::npos) {
            relPermeabilityVert = extractDouble(line);
        } else if (line.find("H_c") != std::string::npos) {
            magCoercivity = extractDouble(line);
        } else if (line.find("J_re") != std::string::npos) {
            sourceCurrentDensityReal = extractDouble(line);
        } else if (line.find("J_im") != std::string::npos) {
            sourceCurrentDensityImag = extractDouble(line);
        } else if (line.find("Sigma") != std::string::npos) {
            electricalConductivity = extractDouble(line);
        } else if (line.find("d_lam") != std::string::npos) {
            lamThickness = extractDouble(line);
        } else if (line.find("Phi_h") != std::string::npos) {
            hysteresisLagMax.setAngleInDegrees(extractDouble(line));
        } else if (line.find("Phi_hx") != std::string::npos) {
            hysteresisLagHorz.setAngleInDegrees(extractDouble(line));
        } else if (line.find("Phi_hy") != std::string::npos) {
            hysteresisLagVert.setAngleInDegrees(extractDouble(line));
        } else if (line.find("LamType") != std::string::npos) {
            lamStrand = static_cast<LamStrandType>(extractInt(line));
        } else if (line.find("LamFill") != std::string::npos) {
            lamFillFactor = extractDouble(line);
        } else if (line.find("NStrands") != std::string::npos) {
            numStrands = extractInt(line);
        } else if (line.find("WireD") != std::string::npos) {
            wireStrandDia = extractDouble(line);
        } else if (line.find("BHPoints") != std::string::npos) {
            int numPoints = extractInt(line);
            linearBH = (numPoints == 0);
            bhPoints.clear();
            bhPoints.reserve(numPoints);

            for (int j = 0; j < numPoints && (i + 1) < lines.size(); ++j) {
                ++i;
                const auto& ptLine = lines[i];
                // Expect "x y" or similar
                std::istringstream iss(ptLine);
                double x = 0.0, y = 0.0;
                if (iss >> x >> y) {
                    bhPoints.emplace_back(x, y);
                }
            }
        }
    }
    return true;
}

bool Material::parseLine(const std::string& /*line*/) {
    // Parsing is now handled in loadFromLines for multi-line BH points.
    // This method is retained for potential future single-line use.
    return true;
}

}  // namespace qmx
