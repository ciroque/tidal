//
// Created by ciroque on 2026-12-27.
//

#include <catch2/catch_all.hpp>

#include <filesystem>
#include <fstream>
#include <string>

#include "../src/app/config/AppConfig.h"
#include "../src/app/config/ConfigFileNotFoundException.h"
#include "../src/app/config/ConfigurationException.h"

namespace {
    const std::string VALID_CONFIG =
            "daysToDisplay=5\n"
            "tide.http-host=api.tidesandcurrents.noaa.gov\n"
            "tide.http-port=443\n"
            "tide.http-rootPath=/api/prod/datagetter?product=predictions\n"
            "tide.station=9447130\n"
            "tide.timezone=lst_ldt\n"
            "weather.http-host=api.weather.gov\n"
            "weather.http-port=443\n"
            "weather.http-rootPath=/gridpoints/\n"
            "weather.office=SEW\n"
            "weather.gridX=119\n"
            "weather.gridY=76\n";

    std::string WriteConfig(const std::string& name, const std::string& contents) {
        auto path = std::filesystem::temp_directory_path() / ("tidal-test-" + name + ".config");
        std::ofstream(path) << contents;
        return path.string();
    }

    std::string Without(std::string config, const std::string& key) {
        auto start = config.find(key + "=");
        auto end = config.find('\n', start);
        return config.erase(start, end - start + 1);
    }

    std::string Replace(std::string config, const std::string& key, const std::string& value) {
        return Without(config, key) + key + "=" + value + "\n";
    }

    bool ProblemsContain(const ConfigurationException& ex, const std::string& problem) {
        for (const auto& p : ex.getProblems()) {
            if (p.find(problem) != std::string::npos) {
                return true;
            }
        }
        return false;
    }
}

TEST_CASE("AppConfig") {
    SECTION("Loads a complete configuration") {
        auto config = AppConfig::Load(WriteConfig("valid", VALID_CONFIG));

        REQUIRE(config.getDaysToDisplay() == 5);
        REQUIRE(config.getTideStation() == "9447130");
        REQUIRE(config.getWeatherGridY() == "76");
        REQUIRE(config.getDisplayTty() == "/dev/tty1");
    }

    SECTION("display.tty is optional and can be overridden") {
        auto config = AppConfig::Load(WriteConfig("tty", VALID_CONFIG + "display.tty=/dev/tty2\n"));

        REQUIRE(config.getDisplayTty() == "/dev/tty2");
    }

    SECTION("Missing file") {
        REQUIRE_THROWS_AS(AppConfig::Load("/nonexistent/tidal.config"), ConfigFileNotFoundException);
    }

    SECTION("Missing required values are all reported") {
        auto config = Without(Without(VALID_CONFIG, "tide.station"), "weather.office");
        try {
            AppConfig::Load(WriteConfig("missing", config));
            FAIL("expected ConfigurationException");
        } catch (const ConfigurationException& ex) {
            REQUIRE(ex.getProblems().size() == 2);
            REQUIRE(ProblemsContain(ex, "missing tide.station"));
            REQUIRE(ProblemsContain(ex, "missing weather.office"));
        }
    }

    SECTION("Empty value counts as missing") {
        REQUIRE_THROWS_AS(
                AppConfig::Load(WriteConfig("empty", Replace(VALID_CONFIG, "tide.http-host", ""))),
                ConfigurationException);
    }

    SECTION("daysToDisplay must be in range") {
        for (const auto& bad : {"0", "8", "-1", "five"}) {
            CAPTURE(bad);
            try {
                AppConfig::Load(WriteConfig("days", Replace(VALID_CONFIG, "daysToDisplay", bad)));
                FAIL("expected ConfigurationException");
            } catch (const ConfigurationException& ex) {
                REQUIRE(ProblemsContain(ex, "daysToDisplay must be"));
            }
        }

        REQUIRE(AppConfig::Load(WriteConfig("days1", Replace(VALID_CONFIG, "daysToDisplay", "1"))).getDaysToDisplay() == 1);
        REQUIRE(AppConfig::Load(WriteConfig("days7", Replace(VALID_CONFIG, "daysToDisplay", "7"))).getDaysToDisplay() == 7);
    }

    SECTION("Values from a previously loaded file don't fill in for missing ones") {
        AppConfig::Load(WriteConfig("first", VALID_CONFIG));

        REQUIRE_THROWS_AS(
                AppConfig::Load(WriteConfig("second", Without(VALID_CONFIG, "tide.station"))),
                ConfigurationException);
    }
}
