
# These tests can use the Catch2-provided main
add_executable(
        tests
        AppConfigTests.cpp
        RawWeatherDatumTests.cpp
        RunLengthEncodingTests.cpp
        TideDataParserTests.cpp
        TimeSeriesBackFillTests.cpp
        TimeSeriesTests.cpp
        TimeTests.cpp
        TimeZoneListener.cpp
        ../src/app/Time.cpp
        ../src/app/TimeSeriesDataPoint.cpp
        ../src/app/config/AppConfig.cpp
        ../src/app/config/ConfigFileNotFoundException.cpp
        ../src/app/config/ConfigReader.cpp
        ../src/app/config/ConfigurationException.cpp
        ../src/app/models/tide/TideDataParser.cpp
        ../src/app/models/utils/TimeSeries.cpp
        ../src/app/models/utils/TimeSeriesBackFill.cpp
        ../src/app/models/weather/RawWeatherDatum.cpp
        ../src/app/models/weather/RunLengthEncoding.cpp
)
target_include_directories(tests PRIVATE "${PROJECT_SOURCE_DIR}")
target_link_libraries(tests PRIVATE Catch2::Catch2WithMain)
