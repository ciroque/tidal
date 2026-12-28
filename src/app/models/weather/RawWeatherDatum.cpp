//
// Created by ciroque on 2021-10-21.
//

#include "RawWeatherDatum.h"
#include "../../Time.h"

#include <string>

std::regex ISO8601_DURATION_HOUR_EXTRACT = std::regex("^/?PT([0-9]+)H$");

RawWeatherDatum::RawWeatherDatum(tm timestamp, int recurrence, double value) : TimeSeriesDataPoint(timestamp, value) {
    this->recurrence = recurrence;
}

int RawWeatherDatum::DetermineRecurrence(const std::string& validTime) {
    int hours = 1;
    auto index = validTime.find(DURATION_DELIMITER);

    if(index != std::string::npos) {
        auto duration = validTime.substr(index);
        std::smatch matches;
        if(std::regex_search(duration, matches, ISO8601_DURATION_HOUR_EXTRACT)) {
            hours = std::stoi(matches[1].str());
        }
    }

    return hours;
}

RawWeatherDatum RawWeatherDatum::Build(const std::string& validTime, double value) {
    int recurrence = DetermineRecurrence(validTime);
    auto timestamp = Time::ParseUtcTimestamp(validTime);
    return {
        timestamp,
        recurrence,
        value
    };
}
