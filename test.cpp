//
// Created by darc on 04/12/2026.
//
#define CATCH_CONFIG_MAIN
#define CATCH_CONFIG_NO_POSIX_SIGNALS
#include "catch.hpp"

#include <sstream>
#include <utility>
#include <vector>

#include "studentas.h"

TEST_CASE("Default constructor initializes empty invalid student", "[Studentas][constructor]") {
    Studentas s;

    REQUIRE(s.vardas().empty());
    REQUIRE(s.pavarde().empty());
    REQUIRE(s.galutinisVid() == Approx(0.0));
    REQUIRE(s.galutinisMed() == Approx(0.0));
    REQUIRE(s.galutinis(Statistika::Vidurkis) == Approx(0.0));
    REQUIRE(s.galutinis(Statistika::Mediana) == Approx(0.0));
    REQUIRE_FALSE(s.valid());
}


