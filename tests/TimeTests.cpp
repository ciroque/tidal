//
// Created by ciroque on 2026-12-27.
//

#include <catch2/catch_all.hpp>

#include <string>

#include "../src/app/Time.h"

namespace {
    // A local time in 2026 (the tests run in Pacific time, see TimeZoneListener.cpp)
    tm LocalTime(int month, int day, int hour, int minute = 0) {
        tm t{};
        t.tm_year = 2026 - 1900;
        t.tm_mon = month - 1;
        t.tm_mday = day;
        t.tm_hour = hour;
        t.tm_min = minute;
        t.tm_isdst = -1;
        std::mktime(&t);
        return t;
    }

    std::string Dates(const tm& from, int days) {
        std::string dates;
        for (int i = 0; i < days; i++) {
            auto day = Time::GetDay(from, i);
            dates += std::to_string(day.tm_mon + 1) + "/" + std::to_string(day.tm_mday) + " ";
        }
        return dates;
    }
}

TEST_CASE("Time") {
    SECTION("GetDay") {
        SECTION("Steps through consecutive dates at midnight") {
            auto day = Time::GetDay(LocalTime(12, 30, 14, 30), 2);

            REQUIRE(day.tm_year == 2027 - 1900);
            REQUIRE(day.tm_mon == 0);
            REQUIRE(day.tm_mday == 1);
            REQUIRE((day.tm_hour == 0 && day.tm_min == 0 && day.tm_sec == 0));
        }

        // tidal redraws at the top of each hour, so the midnight redraw runs at 00:00:0x.
        SECTION("Midnight redraw before the November change keeps every date") {
            REQUIRE(Dates(LocalTime(10, 29, 0, 0), 5) == "10/29 10/30 10/31 11/1 11/2 ");
            REQUIRE(Dates(LocalTime(10, 31, 0, 0), 5) == "10/31 11/1 11/2 11/3 11/4 ");
        }

        SECTION("Midnight redraw before the March change keeps every date") {
            REQUIRE(Dates(LocalTime(3, 6, 0, 0), 5) == "3/6 3/7 3/8 3/9 3/10 ");
        }

        SECTION("Stepping back across a change keeps the date") {
            auto day = Time::GetDay(LocalTime(11, 2, 0, 0), -2);

            REQUIRE((day.tm_mon == 9 && day.tm_mday == 31));
        }
    }

    SECTION("AddHours") {
        SECTION("Crosses midnight") {
            auto t = Time::AddHours(LocalTime(12, 31, 22), 3);
            REQUIRE((t.tm_year == 2027 - 1900 && t.tm_mon == 0 && t.tm_mday == 1 && t.tm_hour == 1));
        }

        SECTION("Counts real hours across the November change") {
            auto start = Time::ParseUtcTimestamp("2026-11-01T07:00:00+00:00");   // 00:00 PDT
            auto pdt = Time::AddHours(start, 1);
            auto pst = Time::AddHours(start, 2);

            REQUIRE((pdt.tm_hour == 1 && pdt.tm_isdst == 1));
            REQUIRE((pst.tm_hour == 1 && pst.tm_isdst == 0));
        }
    }

    SECTION("ParseLocalTimestamp") {
        auto t = Time::ParseLocalTimestamp("2021-08-12 13:00");

        REQUIRE((t.tm_year == 2021 - 1900 && t.tm_mon == 7 && t.tm_mday == 12));
        REQUIRE((t.tm_hour == 13 && t.tm_min == 0));
    }

    SECTION("ParseUtcTimestamp") {
        SECTION("Converts to local time, ignoring the offset and duration suffix") {
            auto t = Time::ParseUtcTimestamp("2021-10-30T12:00:00+00:00/PT1H");
            REQUIRE((t.tm_mday == 30 && t.tm_hour == 5));   // PDT is UTC-7
        }

        SECTION("Winter and summer offsets") {
            REQUIRE(Time::ParseUtcTimestamp("2026-01-15T20:00:00+00:00").tm_hour == 12);   // PST, UTC-8
            REQUIRE(Time::ParseUtcTimestamp("2026-07-15T20:00:00+00:00").tm_hour == 13);   // PDT, UTC-7
        }
    }

    SECTION("SecondsToNextHour") {
        REQUIRE(Time::SecondsToNextHour(LocalTime(6, 1, 14, 0)) == 3600);
        REQUIRE(Time::SecondsToNextHour(LocalTime(6, 1, 14, 59)) == 60);
    }

    SECTION("FormatDate") {
        REQUIRE(Time::FormatDate(LocalTime(3, 8, 0)) == "20260308");
        REQUIRE(Time::FormatDate(Time::GetDay(LocalTime(12, 31, 0), 1)) == "20270101");
    }
}
