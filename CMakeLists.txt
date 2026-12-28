cmake_minimum_required(VERSION 3.18)
project(tidal VERSION 0.2.1)

option(TIDAL_XTESTING "Write rendered frames to /tmp/fb instead of /dev/fb0" OFF)

find_package(Boost 1.83 REQUIRED)
find_package(Catch2 3 REQUIRED)
find_package(OpenSSL REQUIRED)

# lunar (https://github.com/ciroque/lunar) and graphLib are installed under /usr/local by default.
# lunar's static library gets a "-d" suffix when built as Debug, so accept either name.
find_path(LUNAR_INCLUDE_DIR lunar.h PATH_SUFFIXES lunar REQUIRED)
find_library(LUNAR_LIBRARY NAMES lunarstatic lunarstatic-d REQUIRED)
find_path(GRAPHLIB_INCLUDE_DIR graphLib.h PATH_SUFFIXES graphLib REQUIRED)
find_library(GRAPHLIB_LIBRARY NAMES graphLib REQUIRED)

configure_file(TidalConfig.h.in TidalConfig.h)

set(CMAKE_CXX_STANDARD 20)

add_subdirectory(tests)

add_executable(tidal
        include/nlohmann/json.hpp
        src/main.cpp
        src/app/Application.cpp
        src/app/Application.h
        src/app/ConsoleGraphicsMode.cpp
        src/app/ConsoleGraphicsMode.h
        src/app/retrievers/TideRetriever.cpp
        src/app/retrievers/TideRetriever.h
        src/app/retrievers/WeatherRetriever.cpp
        src/app/retrievers/WeatherRetriever.h
        src/app/Time.cpp src/app/Time.h
        src/app/retrievers/Retriever.cpp
        src/app/retrievers/Retriever.h
        src/app/DisplayManager.cpp
        src/app/DisplayManager.h
        src/app/models/DisplayData.cpp
        src/app/models/DisplayData.h
        src/app/models/weather/WeatherParser.cpp
        src/app/models/weather/WeatherParser.h
        src/app/models/tide/TideData.cpp
        src/app/models/tide/TideData.h
        src/app/models/lunar/LunarData.cpp
        src/app/models/lunar/LunarData.h
        src/app/TimeSeriesDataPoint.cpp
        src/app/TimeSeriesDataPoint.h
        src/app/config/AppConfig.cpp
        src/app/config/AppConfig.h
        src/app/config/ConfigReader.cpp
        src/app/config/ConfigReader.h
        src/app/retrievers/LunarRetriever.cpp
        src/app/retrievers/LunarRetriever.h
        src/app/models/Predictions.cpp
        src/app/models/Predictions.h
        src/app/models/DailyPrediction.cpp
        src/app/models/DailyPrediction.h
        src/app/config/ConfigFileNotFoundException.cpp
        src/app/config/ConfigFileNotFoundException.h
        src/app/config/ConfigurationException.cpp
        src/app/config/ConfigurationException.h
        src/app/FrameBufferOpenException.cpp
        src/app/FrameBufferOpenException.h
        src/app/models/weather/WeatherData.cpp
        src/app/models/weather/WeatherData.h
        src/app/models/lunar/LunarPredictions.cpp
        src/app/models/lunar/LunarPredictions.h
        src/app/models/tide/TidePredictions.cpp
        src/app/models/tide/TidePredictions.h
        src/app/models/tide/TideDataParser.cpp
        src/app/models/tide/TideDataParser.h
        src/app/models/weather/WeatherPredictions.cpp
        src/app/models/weather/WeatherPredictions.h
        src/app/models/weather/RawWeatherDatum.cpp
        src/app/models/weather/RawWeatherDatum.h
        src/app/models/weather/RunLengthEncoding.cpp
        src/app/models/weather/RunLengthEncoding.h src/app/models/utils/TimeSeries.cpp src/app/models/utils/TimeSeries.h
        src/app/models/utils/TimeSeriesBackFill.cpp
        src/app/models/utils/TimeSeriesBackFill.h)

include_directories(${Boost_INCLUDE_DIR})
target_include_directories(tidal PUBLIC
        "${PROJECT_BINARY_DIR}"
        "${PROJECT_SOURCE_DIR}"
        "${LUNAR_INCLUDE_DIR}"
        "${GRAPHLIB_INCLUDE_DIR}")

target_link_libraries(tidal
        PUBLIC
        ${LUNAR_LIBRARY}
        ${GRAPHLIB_LIBRARY}
        pthread)
target_link_libraries(tidal
    LINK_PUBLIC
    ${Boost_LIBRARIES}
    OpenSSL::SSL
    OpenSSL::Crypto
)

if(TIDAL_XTESTING)
    target_compile_definitions(tidal PRIVATE XTESTING)
endif()
