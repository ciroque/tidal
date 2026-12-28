//
// Created by Steve Wagner on 9/23/20.
//

#include "Time.h"

#include <ctime>

unsigned int Time::SecondsToNextHour() {
    tm localTime = GetLocalTime();
    unsigned int minutes = 59 - localTime.tm_min;
    unsigned int seconds = 60 - localTime.tm_sec;
    return (minutes * 60) + seconds;
}

unsigned int Time::HoursNow() {
    tm localTime = GetLocalTime();
    return localTime.tm_hour;
}

tm Time::GetLocalTime() {
    time_t ttime = time(0);
    tm* local_time = localtime(&ttime);
    return *local_time;
}

tm Time::GetDay(int daysFromToday) {
    return GetDay(GetLocalTime(), daysFromToday);
}

tm Time::GetDay(const tm& from, int daysFromToday) {
    tm today = from;
    // Step from noon and let mktime work out DST for the target date. Keeping `from`'s time and DST
    // flag lands an hour early on dates past a DST change, which from just after midnight is the
    // previous day.
    today.tm_hour = 12;
    today.tm_isdst = -1;
    today.tm_mday += daysFromToday;
    std::mktime(&today);
    today.tm_hour = 0;
    today.tm_min = 0;
    today.tm_sec = 0;
    return today;
}

tm Time::AddHours(const tm& time, int hours) {
    tm result = time;
    result.tm_hour += hours;
    std::mktime(&result);
    return result;
}

tm Time::ParseLocalTimestamp(const std::string& timestamp) {
    tm result{};
    strptime(timestamp.c_str(), "%Y-%m-%d %H:%M", &result);
    return result;
}

tm Time::ParseUtcTimestamp(const std::string& timestamp) {
    // mktime reads the UTC fields as local time; adding back the local UTC offset at that instant
    // gives the real time, which localtime then expresses in local time.
    tm result{.tm_isdst = -1};
    strptime(timestamp.c_str(), "%Y-%m-%dT%H:%M", &result);
    time_t calTime = mktime(&result);
    auto offset = std::localtime(&calTime)->tm_gmtoff - std::gmtime(&calTime)->tm_gmtoff;
    calTime += offset;
    return *localtime(&calTime);
}
