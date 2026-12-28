//
// Created by ciroque on 2021-11-02.
//

#include <catch2/catch_all.hpp>
#include "../src/app/TimeSeriesDataPoint.h"
#include "../src/app/models/utils/TimeSeriesBackFill.h"

TEST_CASE("TimeSeriesBackFill") {
    SECTION("WithHourlyAverage") {
        SECTION("Fills the missing leading hours with the average for that hour on other days") {
            auto timeSeries = std::vector<TimeSeriesDataPoint> {
                    {tm{.tm_hour = 3, .tm_mday = 3}, 0.0},
                    {tm{.tm_hour = 4, .tm_mday = 3}, 9.0},

                    {tm{.tm_hour = 0, .tm_mday = 4}, 1.0},
                    {tm{.tm_hour = 1, .tm_mday = 4}, 2.0},
                    {tm{.tm_hour = 2, .tm_mday = 4}, 3.0},
                    {tm{.tm_hour = 3, .tm_mday = 4}, 4.0},
                    {tm{.tm_hour = 4, .tm_mday = 4}, 9.0},

                    {tm{.tm_hour = 0, .tm_mday = 5}, 1.0},
                    {tm{.tm_hour = 1, .tm_mday = 5}, 2.0},
                    {tm{.tm_hour = 2, .tm_mday = 5}, 3.0},
                    {tm{.tm_hour = 3, .tm_mday = 5}, 4.0},
                    {tm{.tm_hour = 4, .tm_mday = 5}, 9.0},

                    {tm{.tm_hour = 0, .tm_mday = 6}, 1.0},
                    {tm{.tm_hour = 1, .tm_mday = 6}, 2.0},
                    {tm{.tm_hour = 2, .tm_mday = 6}, 3.0},
                    {tm{.tm_hour = 3, .tm_mday = 6}, 4.0},
                    {tm{.tm_hour = 4, .tm_mday = 6}, 9.0},

                    {tm{.tm_hour = 0, .tm_mday = 7}, 1.0},
                    {tm{.tm_hour = 1, .tm_mday = 7}, 2.0},
                    {tm{.tm_hour = 2, .tm_mday = 7}, 3.0},
                    {tm{.tm_hour = 3, .tm_mday = 7}, 4.0},
                    {tm{.tm_hour = 4, .tm_mday = 7}, 9.0}
            };

            auto filled = TimeSeriesBackFill::WithHourlyAverage(timeSeries);

            REQUIRE(filled.size() == timeSeries.size() + 3);

            REQUIRE(filled.at(0).getTimestamp().tm_hour == 0);
            REQUIRE(filled.at(0).getTimestamp().tm_mday == 3);
            REQUIRE(filled.at(0).getValue() == 1.0);

            REQUIRE(filled.at(1).getTimestamp().tm_hour == 1);
            REQUIRE(filled.at(1).getValue() == 2.0);

            REQUIRE(filled.at(2).getTimestamp().tm_hour == 2);
            REQUIRE(filled.at(2).getValue() == 3.0);

            // The original data follows, untouched
            REQUIRE(filled.at(3).getTimestamp().tm_hour == 3);
            REQUIRE(filled.at(3).getTimestamp().tm_mday == 3);
            REQUIRE(filled.at(3).getValue() == 0.0);
        }

        SECTION("Averages differing values") {
            auto timeSeries = std::vector<TimeSeriesDataPoint> {
                    {tm{.tm_hour = 1, .tm_mday = 3}, 10.0},
                    {tm{.tm_hour = 0, .tm_mday = 4}, 4.0},
                    {tm{.tm_hour = 0, .tm_mday = 5}, 8.0},
            };

            auto filled = TimeSeriesBackFill::WithHourlyAverage(timeSeries);

            REQUIRE(filled.size() == 4);
            REQUIRE(filled.at(0).getTimestamp().tm_hour == 0);
            REQUIRE(filled.at(0).getValue() == 6.0);
        }

        SECTION("Uses the first value when no other day has that hour") {
            auto timeSeries = std::vector<TimeSeriesDataPoint> {
                    {tm{.tm_hour = 2, .tm_mday = 3}, 12.5},
                    {tm{.tm_hour = 3, .tm_mday = 3}, 13.0},
            };

            auto filled = TimeSeriesBackFill::WithHourlyAverage(timeSeries);

            REQUIRE(filled.size() == 4);
            REQUIRE(filled.at(0).getValue() == 12.5);
            REQUIRE(filled.at(1).getValue() == 12.5);
        }

        SECTION("Leaves a series that starts at midnight unchanged") {
            auto timeSeries = std::vector<TimeSeriesDataPoint> {
                    {tm{.tm_hour = 0, .tm_mday = 3}, 1.0},
                    {tm{.tm_hour = 1, .tm_mday = 3}, 2.0},
            };

            REQUIRE(TimeSeriesBackFill::WithHourlyAverage(timeSeries).size() == 2);
        }

        SECTION("Leaves an empty series unchanged") {
            REQUIRE(TimeSeriesBackFill::WithHourlyAverage({}).empty());
        }
    }
}
