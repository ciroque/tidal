//
// Created by ciroque on 2026-12-27.
//

#ifndef TIDAL_CONFIGURATIONEXCEPTION_H
#define TIDAL_CONFIGURATIONEXCEPTION_H

#include <exception>
#include <string>
#include <vector>

// Thrown by AppConfig::Load when required values are missing or invalid; lists every problem found.
class ConfigurationException : public std::exception {
private:
    std::string errorMessage;
    std::vector<std::string> problems;

public:
    ConfigurationException(const std::string& filename, std::vector<std::string> problems);

    [[nodiscard]] const std::vector<std::string>& getProblems() const { return this->problems; }

    [[nodiscard]] const char * what() const noexcept override {
        return this->errorMessage.c_str();
    }
};

#endif //TIDAL_CONFIGURATIONEXCEPTION_H
