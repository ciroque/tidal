//
// Created by ciroque on 2026-12-27.
//

#include "ConfigurationException.h"

#include <utility>

ConfigurationException::ConfigurationException(const std::string& filename, std::vector<std::string> problems)
    : problems(std::move(problems)) {
    this->errorMessage = "Invalid configuration in " + filename + ":";
    for (const auto& problem : this->problems) {
        this->errorMessage += "\n  - " + problem;
    }
}
