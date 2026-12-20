// QuickMachine-X
// Port of FemmBlock from original Quick Machine (Michael Janes / Dakota Power)
// Licensed under GPL v3
//
// Status: Implemented
// Notes:
// - toString matches original FEMM block label format

#include "qmx/core/femm_block.hpp"

#include <sstream>

namespace qmx {

FemmBlock::FemmBlock(const Point& pt, Material* mat, double mesh, int grp)
    : point(pt), material(mat), meshSize(mesh), group(grp) {
    // Original constructor negated Y: Point = new PointF(point.X, -point.Y)
    point.y = -point.y;
}

std::string FemmBlock::toString() const {
    std::ostringstream oss;
    int materialIndex = material ? material->index + 1 : 0;

    oss << point.x << '\t'
        << point.y << '\t'
        << materialIndex << '\t'
        << meshSize << '\t'
        << circuit << '\t'
        << magDirection << '\t'
        << group << '\t'
        << turns << '\t'
        << (external ? 1 : 0);

    return oss.str();
}

}  // namespace qmx
