#include <catch2/catch_test_macros.hpp>
#include "qmx/core/femm_block.hpp"
#include "qmx/core/material.hpp"

TEST_CASE("FemmBlock construction and toString", "[femm_block]") {
    qmx::Material mat;
    mat.index = 3;
    qmx::Point p(1.0, 2.0);
    qmx::FemmBlock block(p, &mat, 0.5, 2);

    REQUIRE(block.point.y == -2.0);

    std::string s = block.toString();
    REQUIRE(s.find("1") != std::string::npos);
    REQUIRE(s.find("-2") != std::string::npos);
    REQUIRE(s.find("4") != std::string::npos);
}
