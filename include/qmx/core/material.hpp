// QuickMachine-X
// Port of FemmMaterial from original Quick Machine (Michael Janes / Dakota Power)
// Licensed under GPL v3

#pragma once

#include <string>
#include <vector>

namespace qmx {

class Material {
public:
    Material() = default;

    bool loadFromFile(const std::string& filePath);

private:
    std::string name_;
    // TODO: port remaining fields from FemmMaterial
};

}  // namespace qmx
