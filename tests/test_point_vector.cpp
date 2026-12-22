#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>
#include "qmx/core/point_vector.hpp"

TEST_CASE("PointVector magnitude and direction", "[point_vector]") {
    qmx::PointVector pv(3.0, 4.0);
    REQUIRE(pv.magnitude() == Catch::Approx(5.0));
}

TEST_CASE("PointVector operators", "[point_vector]") {
    qmx::PointVector a(1.0, 2.0);
    qmx::PointVector b(3.0, 4.0);
    auto sum = a + b;
    REQUIRE(sum.x() == Catch::Approx(4.0));
    REQUIRE(sum.y() == Catch::Approx(6.0));
}
