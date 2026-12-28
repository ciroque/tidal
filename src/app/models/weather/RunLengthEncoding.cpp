//
// Created by ciroque on 2021-10-28.
//

#include "RunLengthEncoding.h"
#include "../../Time.h"

// Using the recurrence value, expand the number of data points appropriately.
// Note, this also converts the RawWeatherDatum to a TimeSeriesDataPoint.
std::vector<TimeSeriesDataPoint> RunLengthEncoding::Decode(std::vector<RawWeatherDatum> data) {
    std::vector<TimeSeriesDataPoint> decoded{};

    for(auto datum : data) {
        for(int index = 0; index < datum.GetRecurrence(); index++) {
            decoded.emplace_back(Time::AddHours(datum.GetTimestamp(), index), datum.GetValue());
        }
    }

    return decoded;
}
