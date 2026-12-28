//
// Created by ciroque on 2021-10-28.
//

#define CATCH_CONFIG_MAIN

#include <catch2/catch_all.hpp>
#include <utility>
#include "../src/app/models/weather/RawWeatherDatum.h"
#include "../src/app/models/weather/RunLengthEncoding.h"

TEST_CASE("RunLengthEncoding") {
    SECTION("Decode") {
        SECTION("No recurrences") {
            tm timestamp { .tm_hour = 0, .tm_mday = 1, .tm_mon = 0, .tm_year = 220 };

            auto input = std::vector<RawWeatherDatum> {
                RawWeatherDatum(timestamp, 1, 0.0)
            };

            REQUIRE(RunLengthEncoding::Decode(input).size() == 1);
            REQUIRE(RunLengthEncoding::Decode(input).at(0).getTimestamp().tm_hour == 0);
        }

        SECTION("Three recurrences") {
            tm timestamp { .tm_hour = 0, .tm_mday = 1, .tm_mon = 0, .tm_year = 220 };

            auto input = std::vector<RawWeatherDatum> {
                RawWeatherDatum(timestamp, 3, 0.0)
            };

            REQUIRE(RunLengthEncoding::Decode(input).size() == 3);
            REQUIRE(RunLengthEncoding::Decode(input).at(0).getTimestamp().tm_hour == 0);
            REQUIRE(RunLengthEncoding::Decode(input).at(1).getTimestamp().tm_hour == 1);
            REQUIRE(RunLengthEncoding::Decode(input).at(2).getTimestamp().tm_hour == 2);
        }

        SECTION("Three recurrences cross midnight") {
            tm timestamp { .tm_hour = 22, .tm_mday = 1, .tm_mon = 0, .tm_year = 220 };

            auto input = std::vector<RawWeatherDatum> {
                RawWeatherDatum(timestamp, 3, 0.0)
            };

            REQUIRE(RunLengthEncoding::Decode(input).size() == 3);
            REQUIRE(RunLengthEncoding::Decode(input).at(0).getTimestamp().tm_hour == 22);
            REQUIRE(RunLengthEncoding::Decode(input).at(1).getTimestamp().tm_hour == 23);
            REQUIRE(RunLengthEncoding::Decode(input).at(2).getTimestamp().tm_hour == 0);
            REQUIRE(RunLengthEncoding::Decode(input).at(2).getTimestamp().tm_mday == 2);
        }

        SECTION("Multiple Datum") {
            tm timestamp1 { .tm_hour = 0, .tm_mday = 1, .tm_mon = 0, .tm_year = 220 };
            tm timestamp2 { .tm_hour = 3, .tm_mday = 1, .tm_mon = 0, .tm_year = 220 };

            auto input = std::vector<RawWeatherDatum> {
                RawWeatherDatum(timestamp1, 3, 10.0),
                RawWeatherDatum(timestamp2, 6, 20.0)
            };

            REQUIRE(RunLengthEncoding::Decode(input).size() == 9);
            REQUIRE(RunLengthEncoding::Decode(input).at(0).getTimestamp().tm_hour == 0);
            REQUIRE(RunLengthEncoding::Decode(input).at(0).getValue() == 10.0);

            REQUIRE(RunLengthEncoding::Decode(input).at(1).getTimestamp().tm_hour == 1);
            REQUIRE(RunLengthEncoding::Decode(input).at(1).getValue() == 10.0);

            REQUIRE(RunLengthEncoding::Decode(input).at(2).getTimestamp().tm_hour == 2);
            REQUIRE(RunLengthEncoding::Decode(input).at(2).getValue() == 10.0);

            REQUIRE(RunLengthEncoding::Decode(input).at(3).getTimestamp().tm_hour == 3);
            REQUIRE(RunLengthEncoding::Decode(input).at(3).getValue() == 20.0);

            REQUIRE(RunLengthEncoding::Decode(input).at(8).getTimestamp().tm_hour == 8);
            REQUIRE(RunLengthEncoding::Decode(input).at(8).getValue() == 20.0);
        }

        SECTION("Across fall back, each hour is a real hour") {
            auto input = std::vector<RawWeatherDatum> {
                RawWeatherDatum::Build("2026-11-01T07:00:00+00:00/PT4H", 0.0)   // 00:00 PDT for 4 hours
            };
            auto decoded = RunLengthEncoding::Decode(input);

            REQUIRE(decoded.size() == 4);
            REQUIRE((decoded.at(0).getTimestamp().tm_hour == 0 && decoded.at(0).getTimestamp().tm_isdst == 1));
            REQUIRE((decoded.at(1).getTimestamp().tm_hour == 1 && decoded.at(1).getTimestamp().tm_isdst == 1));
            REQUIRE((decoded.at(2).getTimestamp().tm_hour == 1 && decoded.at(2).getTimestamp().tm_isdst == 0));
            REQUIRE((decoded.at(3).getTimestamp().tm_hour == 2 && decoded.at(3).getTimestamp().tm_isdst == 0));
        }

        SECTION("Across spring forward, 02:00 is skipped") {
            auto input = std::vector<RawWeatherDatum> {
                RawWeatherDatum::Build("2026-03-08T08:00:00+00:00/PT3H", 0.0)   // 00:00 PST for 3 hours
            };
            auto decoded = RunLengthEncoding::Decode(input);

            REQUIRE(decoded.size() == 3);
            REQUIRE(decoded.at(0).getTimestamp().tm_hour == 0);
            REQUIRE(decoded.at(1).getTimestamp().tm_hour == 1);
            REQUIRE(decoded.at(2).getTimestamp().tm_hour == 3);
        }
    }
}
