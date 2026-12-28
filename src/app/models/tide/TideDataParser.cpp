//
// Created by ciroque on 2021-10-21.
//
#include <iostream>
#include <string>

#include <include/nlohmann/json.hpp>
#include "TideDataParser.h"

using json = nlohmann::json;

// Expects NOAA's {"predictions": [{"t": "YYYY-MM-DD HH:MM", "v": "<feet>"}, ...]}.
// A response that can't be used (invalid JSON, an {"error": ...} reply, or the "[]" the
// Retriever returns when the request fails) yields no levels instead of throwing, and a
// malformed entry is skipped, so one bad value can't stop the hourly update.
std::vector<TimeSeriesDataPoint> TideDataParser::Parse(const std::string& data) {
    std::vector<TimeSeriesDataPoint> tideLevels;

    json j = json::parse(data, nullptr, false);
    if (j.is_discarded()) {
        std::cerr << "TideDataParser: response is not valid JSON" << std::endl;
        return tideLevels;
    }

    if (!j.is_object() || !j.contains("predictions") || !j["predictions"].is_array()) {
        if (j.is_object() && j.contains("error")) {
            std::cerr << "TideDataParser: NOAA returned an error: " << j["error"].dump() << std::endl;
        }
        return tideLevels;
    }

    for (const auto& entry : j["predictions"]) {
        try {
            auto timestamp = entry.at("t").get<std::string>();
            auto value = std::stod(entry.at("v").get<std::string>());
            tideLevels.emplace_back(timestamp, value);
        } catch (const std::exception& ex) {
            std::cerr << "TideDataParser: skipping malformed entry " << entry.dump() << ": " << ex.what() << std::endl;
        }
    }

    return tideLevels;
}
