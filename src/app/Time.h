//
// Created by Steve Wagner on 9/23/20.
//

#ifndef TIDAL_TIME_H
#define TIDAL_TIME_H

#include <ctime>
#include <string>

class Time {
public:
    static tm GetLocalTime();
    static unsigned int SecondsToNextHour();
    static unsigned int HoursNow();
    static tm GetDay(int daysFromToday = 0);
    // The local date daysFromToday after `from`, at 00:00.
    static tm GetDay(const tm& from, int daysFromToday);

    // `time` plus a number of whole hours, as local time (an hour past 01:00 PDT on the November
    // change is 01:00 PST).
    static tm AddHours(const tm& time, int hours);

    // A NOAA timestamp, already in local time: "YYYY-MM-DD HH:MM".
    static tm ParseLocalTimestamp(const std::string& timestamp);

    // An NWS timestamp in UTC, "YYYY-MM-DDTHH:MM..." (anything after the minutes, such as the
    // "+00:00/PT1H" offset and duration, is ignored), converted to local time.
    static tm ParseUtcTimestamp(const std::string& timestamp);
};

#endif //TIDAL_TIME_H
