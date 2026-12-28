//
// Created by ciroque on 2026-12-27.
//

#include "TimeSeriesBackFill.h"
#include "TimeSeries.h"

std::vector<TimeSeriesDataPoint> TimeSeriesBackFill::WithHourlyAverage(std::vector<TimeSeriesDataPoint> series) {
    if (series.empty()) {
        return series;
    }

    const auto first = series.front();
    const auto firstTimestamp = first.getTimestamp();

    // Averages come from the series as given; the fill-in values are added afterwards.
    std::vector<TimeSeriesDataPoint> fill;
    for (int hour = 0; hour < firstTimestamp.tm_hour; hour++) {
        auto valuesAtHour = TimeSeries::ValuesForHour(series, hour);
        double value = valuesAtHour.empty() ? first.getValue() : TimeSeries::AverageValue(valuesAtHour);

        tm timestamp = firstTimestamp;
        timestamp.tm_hour = hour;
        fill.emplace_back(timestamp, value);
    }

    series.insert(series.begin(), fill.begin(), fill.end());
    return series;
}
