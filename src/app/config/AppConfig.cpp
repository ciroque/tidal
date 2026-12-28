//
// Created by swagner on 8/14/21.
//

#include "AppConfig.h"
#include "ConfigurationException.h"

#include <string>
#include <vector>

namespace {
    // The NWS gridpoint forecast covers about a week, so more days would have no weather data.
    const int MIN_DAYS_TO_DISPLAY = 1;
    const int MAX_DAYS_TO_DISPLAY = 7;
}

AppConfig AppConfig::Load()
{
    return Load("tidal.config");
}

AppConfig AppConfig::Load(std::string path)
{
    auto config = AppConfig();
    auto reader = ConfigReader::getInstance();
    std::vector<std::string> problems;

    // ConfigReader drops keys with empty values, so "present" also means "not empty".
    auto require = [&](const std::string& key, std::string& value) {
        if (!reader->getValue(key, value)) {
            problems.push_back("missing " + key);
        }
    };

    reader->readConfig(path);

    if (!reader->getValue("daysToDisplay", config.daysToDisplay)) {
        problems.emplace_back("missing daysToDisplay");
    } else if (config.daysToDisplay < MIN_DAYS_TO_DISPLAY || config.daysToDisplay > MAX_DAYS_TO_DISPLAY) {
        problems.push_back("daysToDisplay must be a whole number from "
                           + std::to_string(MIN_DAYS_TO_DISPLAY) + " to " + std::to_string(MAX_DAYS_TO_DISPLAY)
                           + ", got " + std::to_string(config.daysToDisplay));
    }

    require("tide.http-host", config.tideHttpHost);
    require("tide.http-port", config.tideHttpPort);
    require("tide.http-rootPath", config.tideHttpRootPath);
    require("tide.station", config.tideStation);
    require("tide.timezone", config.tideTimezone);

    require("weather.http-host", config.weatherHttpHost);
    require("weather.http-port", config.weatherHttpPort);
    require("weather.http-rootPath", config.weatherHttpRootPath);
    require("weather.office", config.weatherNwsOffice);
    require("weather.gridX", config.weatherNwsGridX);
    require("weather.gridY", config.weatherNwsGridY);

    // Optional: defaults to /dev/tty1.
    reader->getValue("display.tty", config.displayTty);

    if (!problems.empty()) {
        throw ConfigurationException(path, problems);
    }

    return config;
}
