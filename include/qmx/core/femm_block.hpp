// QuickMachine-X
// Port of FemmBlock from original Quick Machine (Michael Janes / Dakota Power)
// Licensed under GPL v3
//
// Status: Implemented
// Notes:
// - Original naming preserved
// - Point Y is stored as provided (original negated Y on construction)
// - Material referenced by pointer or index

#pragma once

#include "qmx/core/point.hpp"
#include "qmx/core/material.hpp"

#include <string>

namespace qmx {

class FemmBlock {
public:
    FemmBlock() = default;
    FemmBlock(const Point& point, Material* material, double meshSize, int group);

    Point point;
    Material* material = nullptr;
    double meshSize = -1.0;
    int group = 0;
    double magDirection = 0.0;
    int turns = 1;
    bool external = false;
    int circuit = 0;

    std::string toString() const;
};

}  // namespace qmx
