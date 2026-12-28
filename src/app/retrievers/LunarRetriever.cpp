//
// Created by swagner on 9/8/21.
//

#include "LunarRetriever.h"

LunarRetriever::LunarRetriever(AppConfig *config, const tm& now) : now(now) {
    this->config = config;
}

std::vector<LunarData> LunarRetriever::Retrieve() {
    auto data = std::vector<LunarData>();

    // Same as Lunar::CalculateMoonPhase(), which reads the clock and uses today's local date.
    auto firstMoonPhase = LunarData(Lunar::CalculateMoonPhase(now.tm_year + 1900, now.tm_mon + 1, now.tm_mday));
    data.push_back(firstMoonPhase);

    for(int i = 1; i < config->getDaysToDisplay(); i++) {
        int nextJulianDay = firstMoonPhase.julianDay + i;
        auto nextMoonPhase = LunarData(Lunar::CalculateMoonPhase(nextJulianDay));
        data.push_back(nextMoonPhase);
    }

    return data;
}
