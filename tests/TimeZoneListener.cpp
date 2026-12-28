//
// Created by ciroque on 2026-12-27.
//

#include <catch2/catch_all.hpp>

#include <cstdlib>
#include <ctime>

// Times from NOAA and NWS are converted to local time, so the expected values in the tests
// depend on the time zone. Run every test in the tide station's zone (Pacific), whatever TZ
// the machine running them has.
class TimeZoneListener : public Catch::EventListenerBase {
public:
    using Catch::EventListenerBase::EventListenerBase;

    void testRunStarting(Catch::TestRunInfo const&) override {
        setenv("TZ", "America/Los_Angeles", 1);
        tzset();
    }
};

CATCH_REGISTER_LISTENER(TimeZoneListener)
