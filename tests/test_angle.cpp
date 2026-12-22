#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>
#include "qmx/core/angle.hpp"

TEST_CASE("Angle normalization", "[angle]") {
    qmx::Angle a;
    a.setAngleInDegrees(370.0);
    REQUIRE(a.angleInDegrees() == Catch::Approx(10.0));
}

TEST_CASE("Angle diff", "[angle]") {
    qmx::Angle a1;
    a1.setAngleInDegrees(10.0);
    qmx::Angle a2;
    a2.setAngleInDegrees(350.0);
    auto d = qmx::Angle::diff(a1, a2);
    REQUIRE(d.angleInDegrees() == Catch::Approx(20.0));
}

TEST_CASE("Angle operators", "[angle]") {
    qmx::Angle a;
    a.setAngleInDegrees(90.0);
    auto result = a * 2.0;
    REQUIRE(result.angleInDegrees() == Catch::Approx(180.0));
}
