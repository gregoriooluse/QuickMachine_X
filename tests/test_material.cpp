#include <catch2/catch_test_macros.hpp>
#include "qmx/core/material.hpp"

TEST_CASE("Material default state", "[material]") {
    qmx::Material m;
    REQUIRE(m.linearBH == true);
    REQUIRE(m.relPermeabilityHorz == 1.0);
    REQUIRE(m.bhPoints.empty());
}

TEST_CASE("Material load from lines", "[material]") {
    qmx::Material m;
    std::vector<std::string> lines = {
        "BlockName = \"Steel\"",
        "Mu_x = 1000",
        "Mu_y = 1000",
        "BHPoints = 2",
        "0 0",
        "1 1.5"
    };
    REQUIRE(m.loadFromLines(lines));
    REQUIRE(m.name == "Steel");
    REQUIRE(m.relPermeabilityHorz == 1000.0);
    REQUIRE(m.bhPoints.size() == 2);
    REQUIRE(m.linearBH == false);
}
