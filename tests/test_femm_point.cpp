#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>
#include "qmx/core/femm_point.hpp"

TEST_CASE("FemmPoint construction and accessors", "[femm_point]") {
    qmx::PointVector pv(10.0, 20.0);
    qmx::FemmPoint pt(pv, 5);

    REQUIRE(pt.indexLocal == 5);
    REQUIRE(pt.x() == 10.0);
    REQUIRE(pt.y() == 20.0);
}

TEST_CASE("FemmPoint addAngle", "[femm_point]") {
    qmx::PointVector pv(1.0, 0.0);
    qmx::FemmPoint pt(pv, 0);
    qmx::Angle a;
    a.setAngleInDegrees(90.0);
    pt.addAngle(a);
    REQUIRE(pt.x() == Catch::Approx(0.0).margin(1e-6));
    REQUIRE(pt.y() == Catch::Approx(1.0).margin(1e-6));
}
