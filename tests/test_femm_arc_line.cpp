#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>
#include "qmx/core/femm_arc_line.hpp"

TEST_CASE("FemmArcLine line detection", "[femm_arc_line]") {
    qmx::FemmPoint start(qmx::PointVector(0, 0), 0);
    qmx::FemmPoint end(qmx::PointVector(1, 0), 1);
    qmx::FemmArcLine line(&start, &end);

    REQUIRE(line.isLine() == true);
}

TEST_CASE("FemmArcLine arc", "[femm_arc_line]") {
    qmx::FemmPoint start(qmx::PointVector(1, 0), 0);
    qmx::FemmPoint end(qmx::PointVector(0, 1), 1);
    qmx::Angle arc;
    arc.setAngleInDegrees(90.0);
    qmx::FemmArcLine al(&start, &end, arc);

    REQUIRE(al.isLine() == false);
    REQUIRE(al.arcAngle.angleInDegrees() == Catch::Approx(90.0));
}
