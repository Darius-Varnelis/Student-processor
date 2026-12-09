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


TEST_CASE("Stream constructor and skaiciuotiGalutini calculation of average and median", "[Studentas][skaiciuotiGalutini]") {
    SECTION("Valid input with different average and median") {
        std::istringstream iss("Jonas Jonaitis 2 8 9 10 5");
        Studentas s(iss, 4);

        REQUIRE(s.valid());
        REQUIRE(s.vardas() == "Jonas");
        REQUIRE(s.pavarde() == "Jonaitis");

        s.skaiciuotiGalutini(Statistika::Abu);
        // Average of {2, 8, 9, 10} = 7.25 -> 0.4 * 7.25 + 0.6 * 5 = 5.9
        // Median of {2, 8, 9, 10} = 8.5   -> 0.4 * 8.5  + 0.6 * 5 = 6.4
        REQUIRE(s.galutinisVid() == Approx(5.9));
        REQUIRE(s.galutinisMed() == Approx(6.4));
        REQUIRE(s.galutinis(Statistika::Vidurkis) == Approx(5.9));
        REQUIRE(s.galutinis(Statistika::Mediana) == Approx(6.4));
    }

    SECTION("Zero homework grades uses only exam weight") {
        std::istringstream iss("Asta Astaite 10");
        Studentas s(iss, 0);

        REQUIRE(s.valid());
        s.skaiciuotiGalutini(Statistika::Abu);
        REQUIRE(s.galutinisVid() == Approx(6.0));
        REQUIRE(s.galutinisMed() == Approx(6.0));
    }

    SECTION("Invalid inputs mark student as invalid") {
        std::istringstream outOfRange("Petras Petraitis 8 11 9");
        Studentas s1(outOfRange, 2);
        REQUIRE_FALSE(s1.valid());

        std::istringstream tooFew("Petras Petraitis 8 9");
        Studentas s2(tooFew, 2);
        REQUIRE_FALSE(s2.valid());

        std::istringstream extraToken("Petras Petraitis 8 9 10 extra");
        Studentas s3(extraToken, 2);
        REQUIRE_FALSE(s3.valid());
    }
}

TEST_CASE("Stream extraction operator>> parses student line and calculates grades", "[Studentas][io]") {
    SECTION("Valid line") {
        std::istringstream iss("Ona Onaite 6 8 10 9\n");
        Studentas s;

        REQUIRE(static_cast<bool>(iss >> s));
        REQUIRE(s.valid());
        REQUIRE(s.vardas() == "Ona");
        REQUIRE(s.pavarde() == "Onaite");
        REQUIRE(s.galutinisVid() == Approx(8.6));
        REQUIRE(s.galutinisMed() == Approx(8.6));
    }

    SECTION("Invalid grade sets stream failbit") {
        std::istringstream iss("Ona Onaite 6 abc 9\n");
        Studentas s;

        REQUIRE_FALSE(static_cast<bool>(iss >> s));
        REQUIRE_FALSE(s.valid());
    }
}

TEST_CASE("Copy and move preserve Studentas state", "[Studentas][copy-move]") {
    std::istringstream iss("Tomas Tomaitis 10 10 10\n");
    Studentas original;
    REQUIRE(static_cast<bool>(iss >> original));

    Studentas copied(original);
    REQUIRE(copied.valid());
    REQUIRE(copied.vardas() == "Tomas");
    REQUIRE(copied.pavarde() == "Tomaitis");
    REQUIRE(copied.galutinisVid() == Approx(10.0));
    REQUIRE(copied.galutinisMed() == Approx(10.0));

    Studentas assigned;
    assigned = original;
    REQUIRE(assigned.valid());
    REQUIRE(assigned.vardas() == "Tomas");
    REQUIRE(assigned.galutinisVid() == Approx(10.0));

    assigned = assigned;
    REQUIRE(assigned.valid());
    REQUIRE(assigned.vardas() == "Tomas");

    Studentas moved(std::move(copied));
    REQUIRE(moved.valid());
    REQUIRE(moved.vardas() == "Tomas");
    REQUIRE(moved.galutinisVid() == Approx(10.0));
}

TEST_CASE("Sorting and splitting Studentas vectors", "[Studentas][algorithms]") {
    std::istringstream iss(
        "Zita Zitaite 10 10\n"
        "Aidas Aidaitis 3 4\n"
        "Mantas Mantaitis 5 5\n"
    );

    std::vector<Studentas> grupe;
    Studentas s;
    while (iss >> s) {
        grupe.push_back(s);
    }
    REQUIRE(grupe.size() == 3);

    SECTION("Sort by name ascending") {
        rusiuotiStudentus(grupe, Rusiuoti::Varda, Tvarka::Didejimo);
        REQUIRE(grupe[0].vardas() == "Aidas");
        REQUIRE(grupe[1].vardas() == "Mantas");
        REQUIRE(grupe[2].vardas() == "Zita");
    }

    SECTION("Sort by final grade descending") {
        rusiuotiStudentus(grupe, Rusiuoti::Pazymi, Tvarka::Mazejimo, Statistika::Vidurkis);
        REQUIRE(grupe[0].vardas() == "Zita");
        REQUIRE(grupe[1].vardas() == "Mantas");
        REQUIRE(grupe[2].vardas() == "Aidas");
    }

    SECTION("Split passing and failing students at ISLAIKYMO_RIBA") {
        std::vector<Studentas> nuskriaustukai;
        skirstytiStudentus(grupe, nuskriaustukai, Statistika::Vidurkis);

        REQUIRE(grupe.size() == 2);
        REQUIRE(nuskriaustukai.size() == 1);
        REQUIRE(nuskriaustukai[0].vardas() == "Aidas");
        REQUIRE(nuskriaustukai[0].galutinisVid() < ISLAIKYMO_RIBA);
    }
}