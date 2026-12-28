//
// Created by ciroque on 2026-12-27.
//

#ifndef TIDAL_TIMESERIESBACKFILL_H
#define TIDAL_TIMESERIESBACKFILL_H

#include <vector>
#include "../../TimeSeriesDataPoint.h"

class TimeSeriesBackFill {
public:
    // Fills in the hours before the series' first entry, back to 00:00 of that day.
    //
    // Each missing hour gets the average of the series' values at that hour on the other days,
    // which follows the usual shape of a day (e.g. temperature rising through the morning).
    // If no other day has a value at that hour, the first entry's value is used instead.
    // An empty series, or one that already starts at 00:00, is returned unchanged.
    static std::vector<TimeSeriesDataPoint> WithHourlyAverage(std::vector<TimeSeriesDataPoint> series);
};

#endif //TIDAL_TIMESERIESBACKFILL_H
