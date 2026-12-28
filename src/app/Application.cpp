//
// Created by Steve Wagner on 9/20/20.
//

#include <iomanip>
#include <iostream>
#include <thread>
#include <zconf.h>
#include <csignal>
#include <src/app/models/Predictions.h>

#include "Application.h"
#include "ConsoleGraphicsMode.h"
#include "Time.h"
#include "src/app/retrievers/LunarRetriever.h"
#include "src/app/retrievers/TideRetriever.h"
#include "src/app/retrievers/WeatherRetriever.h"
#include "src/app/models/DisplayData.h"

Application::Application() = default;

Application::~Application() = default;

void Application::Run() {
    LoadConfig();
    RegisterSignalHandlers();
#ifndef XTESTING
    // Frames go to the real framebuffer, so keep the text console from drawing over them.
    // Skipped for XTESTING builds, which write to /tmp/fb and shouldn't blank the developer's console.
    ConsoleGraphicsMode::Enter(config.getDisplayTty());
#endif
    std::thread hourly (&Application::HourlyUpdate, this);
    hourly.join();
}

void Application::LoadConfig() {
    this->config = AppConfig::Load();
}

void Application::RegisterSignalHandlers() {
    signal(SIGTERM, SignalHandler);
    signal(SIGINT, SignalHandler);
    signal(SIGKILL, SignalHandler);
}

void Application::HourlyUpdate() {
    try {
        auto dataManager = Predictions(&config);

        while(true) {
            auto now = Time::GetLocalTime();
            auto displayData = dataManager.BuildDisplayData(now);
            LogHourlyUpdateToConsole(displayData);

            Application::DisplayMgr.Render(displayData);

            // Read the clock again: the sleep has to start from when rendering finished.
            auto renderedAt = Time::GetLocalTime();
            unsigned int secondsToNextHour = Time::SecondsToNextHour(renderedAt);
            DisplaySecondsToNextUpdate(secondsToNextHour, renderedAt);
            sleep(secondsToNextHour);
        }
    } catch(std::exception& ex) {
        std::cout << "EXCEPTION: " << ex.what() << std::endl;
    }
}

void Application::LogHourlyUpdateToConsole(const DisplayData &displayData) {
    std::cout << "HourlyUpdate: hour: " << displayData.hour << std::endl;
}

void Application::DisplaySecondsToNextUpdate(unsigned int secondsToNextHour, const tm& lt) {
    std::cout
        << secondsToNextHour
        << " seconds from "
        << std::setfill('0')
        << std::setw(2)
        << lt.tm_hour
        << ":"
        << std::setfill('0')
        << std::setw(2)
        << lt.tm_min
        << ":"
        << std::setfill('0')
        << std::setw(2)
        << lt.tm_sec
        << std::endl;
}

void Application::SignalHandler(int signum) {
    std::cout << "Received signal: " << signum << std::endl;
    if(signum == SIGTERM
       || signum == SIGINT
       || signum == SIGKILL) {
        exit(signum);
    }
}
