#include <catch2/catch_test_macros.hpp>
#include "qmx/core/point.hpp"

TEST_CASE("Point construction", "[point]") {
    qmx::Point p(1.5, -2.5);
    REQUIRE(p.x == 1.5);
    REQUIRE(p.y == -2.5);
}

TEST_CASE("Point default", "[point]") {
    qmx::Point p;
    REQUIRE(p.x == 0.0);
    REQUIRE(p.y == 0.0);
}
