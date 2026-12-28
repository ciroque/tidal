# tidal

**tidal** is software that pulls data from various sources and renders the data on a Raspberry Pi - driven 
display. The impetus for creating this project was to have the ability to see the tide levels at a glance 
to help facilitate activity on our local bay; kayaking, swimming, fishing, etc. 

![Screen capture of tidal](./tidal_20211003_1203.png)

Each day gets a column showing the moon phase, the tide curve with its highs and lows, and the temperature and
"feels like" temperature. tidal redraws the display at the top of every hour.

## Building

tidal is C++20 built with CMake. It needs:

- Boost (1.83 or newer; Beast and Asio are header-only), OpenSSL 3 and Catch2 v3
- [lunar](https://github.com/ciroque/lunar), for the moon phase: build its `lunarstatic` target and install
  `lunar.h` and `liblunarstatic.a` (or the Debug `liblunarstatic-d.a`) under `/usr/local`
- graphLib, the drawing library (a private repository): build `libgraphLib.a` with its `comp.sh` and install it
  with `graphLib.h` under `/usr/local`

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
TZ=America/Los_Angeles ./build/tests/tests   # the weather tests expect Pacific time
```

By default tidal draws to `/dev/fb0`. Configure with `-DTIDAL_XTESTING=ON` to write frames to `/tmp/fb` instead,
for trying it out away from the Pi.

## Configuration

tidal reads `tidal.config` from its working directory: `key=value` lines, `#` for comments.

| Key | Meaning |
|---|---|
| `daysToDisplay` | Number of days (columns) to show, 1 to 7 |
| `tide.*` | NOAA host, port and path, plus the tide `station` and `timezone` |
| `weather.*` | NWS host, port and path, plus the forecast `office` and `gridX` / `gridY` |
| `display.tty` | Optional. The console shown on the display, default `/dev/tty1` |

Every key except `display.tty` is required. If any are missing, or `daysToDisplay` is out of range, tidal lists the
problems and exits.

## Releases and running on the Pi

Every pull request and push to `master` is built and tested by GitHub Actions on an aarch64 runner. To publish a
release, bump `project(tidal VERSION x.y.z)` in `CMakeLists.txt`, merge, and push a matching tag:

```sh
git tag -a v0.2.1 -m "tidal 0.2.1" && git push origin v0.2.1
```

The release contains `tidal-x.y.z-aarch64.tar.gz` (the binary, `tidal.config`, a systemd unit and install notes)
and its `.sha256`. Installing it on the Pi is covered in [deploy/README.md](../deploy/README.md). While it runs, tidal
puts the display's console into graphics mode, so log lines and system messages can't draw over the display; its
logs go to the journal instead.

## tidal data model

### Sources

There are three sources of data for tidal:

1. Lunar Data: [lunar library](https://github.com/ciroque/lunar)
2. Tide Data: [NOAA Tide Data API](https://api.tidesandcurrents.noaa.gov/api/prod/)
3. Weather Data: [National Weather Service API](https://www.weather.gov/documentation/services-web-api)

Each source has an associated *Retriever class that connects to the service to gather the data for its respective data.

#### Lunar Phase Data - lunar library

This is a library that calculates the phase of the moon based on historically known locations. Given a Julian Date the library
returns a data structure with this shape:

```c
struct Phase {
    int julianDay;
    double phase;          // 0 to 1 through the lunar cycle; drives the moon drawing
    enum Segment segment;  // New, WaxingCrescent, ... named part of the cycle
    double visible;        // fraction of the moon that is lit, shown as a percentage
};
```

#### Tide Data - NOAA Tide Data API

This is a web service provided by the National Oceanic and Atmospheric Administration. Details of the JSON format / content 
returned from the service can be found in [the api documentation](https://api.tidesandcurrents.noaa.gov/api/prod/).
tidal requests hourly predictions; each has a timestamp (`t`) and a level in feet (`v`).

A sample of the data can be found [in the docs directory](./RawTideData.json).

#### Weather Data - National Weather Service API

This is a web service provided by the National Weather Service. Details of the JSON format / content returned from the service
can be found in [the api documentation](https://www.weather.gov/documentation/services-web-api).

The gridpoint forecast gives each value with an ISO 8601 duration (for example `2021-10-21T18:00:00+00:00/PT3H` covers three
hours). tidal converts the times to local time, expands each value to one per hour, and fills in the hours of today that
have already passed using the average for that hour on the following days.

A sample of the data can be found [in the docs directory](./RawWeatherData.json).

### Transformation

The data from the different sources is disparate enough that a transformation step is needed to alter the shape of the data to
make rendering the data easier. The classes that represent the data internally to tidal follow this model:

![Display Data Class Diagram    ](./DisplayDataClasses.svg)

The primary motivation for this data model is to shape the data into a form that allows tidal to show the data for a given day.
The DisplayManager should not have the responsibility of correlating data from across the different data sources. 
That correlation is the responsibility of a focused class, the Predictions class.

#### Transformation process

As noted above, each data source has an associated *Retriever class that handles communication with the associated service.

Every hour the Application asks the Predictions class for a DisplayData instance. Predictions loads the data from each source
through LunarPredictions, TidePredictions and WeatherPredictions, which use the Retrievers, and combines it into one DailyPrediction
per day, along with the highest and lowest tide level and temperature across all days for scaling the charts. The DisplayData
instance is then handed off to the DisplayManager for rendering.

The following diagram shows the high-level logic flow.

![Display Update Sequence Diagram](./DisplayUpdateSequence.svg)

## Contributors

- [DoctorAkula (aka Bob)](https://github.com/doctorakula)
- [ciroque](https://github.com/ciroque)
