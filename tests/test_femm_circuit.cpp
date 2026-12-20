#include <catch2/catch_test_macros.hpp>
#include "qmx/core/femm_circuit.hpp"

TEST_CASE("FemmCircuit construction and export", "[femm_circuit]") {
    qmx::FemmCircuit c(true, 10.5, 1, "PhaseA");

    REQUIRE(c.isSeries == true);
    REQUIRE(c.ampRe == 10.5);
    REQUIRE(c.name == "PhaseA");

    std::string s = c.toString();
    REQUIRE(s.find("PhaseA") != std::string::npos);
    REQUIRE(s.find("10.5") != std::string::npos);
    REQUIRE(s.find("<BeginCircuit>") != std::string::npos);
}
