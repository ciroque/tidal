//
// Created by ciroque on 2026-12-27.
//

#include <catch2/catch_all.hpp>

#include "../src/app/models/tide/TideDataParser.h"

TEST_CASE("TideDataParser") {
    SECTION("Parses NOAA predictions") {
        auto levels = TideDataParser::Parse(R"({"predictions": [
            {"t": "2021-08-12 00:00", "v": "6.806"},
            {"t": "2021-08-12 01:00", "v": "5.030"}
        ]})");

        REQUIRE(levels.size() == 2);
        REQUIRE(levels.at(0).getTimestamp().tm_mday == 12);
        REQUIRE(levels.at(1).getTimestamp().tm_hour == 1);
        // Parsed as double: no float rounding (6.806f would be 6.80600023...)
        REQUIRE(levels.at(0).getValue() == 6.806);
        REQUIRE(levels.at(1).getValue() == 5.030);
    }

    SECTION("Skips malformed entries and keeps the rest") {
        auto levels = TideDataParser::Parse(R"({"predictions": [
            {"t": "2021-08-12 00:00", "v": "6.806"},
            {"t": "2021-08-12 01:00", "v": ""},
            {"t": "2021-08-12 02:00", "v": "n/a"},
            {"t": "2021-08-12 03:00"},
            {"t": "2021-08-12 04:00", "v": 4.1},
            {"t": "2021-08-12 05:00", "v": "4.145"}
        ]})");

        REQUIRE(levels.size() == 2);
        REQUIRE(levels.at(0).getValue() == 6.806);
        REQUIRE(levels.at(1).getTimestamp().tm_hour == 5);
    }

    SECTION("Unusable responses yield no levels") {
        REQUIRE(TideDataParser::Parse("[]").empty());   // what Retriever returns on failure
        REQUIRE(TideDataParser::Parse("not json").empty());
        REQUIRE(TideDataParser::Parse(R"({"error": {"message": "No Predictions data was found."}})").empty());
        REQUIRE(TideDataParser::Parse(R"({"predictions": "oops"})").empty());
    }
}
