//
// Created by Steve Wagner on 9/23/20.
//


#include <iostream>

#include "TideRetriever.h"
#include "src/app/Time.h"

std::string TideRetriever::Retrieve() {
    std::cout << "TideRetriever::Retrieve" << std::endl;
    return this->Retriever::Retrieve(config->getTideHttpHost(), config->getTideHttpPort(), this->BuildPath());
}

std::string TideRetriever::BuildPath() {
    auto start = Time::FormatDate(Time::GetDay(now, 0));
    auto end = Time::FormatDate(Time::GetDay(now, config->getDaysToDisplay()));

    std::string params = "&begin_date=" + start
            + "&end_date=" + end
            + "&time_zone=" + config->getTideTimezone()
            + "&station=" + config->getTideStation();

    return config->getTideHttpRootPath() + params;
}

TideRetriever::TideRetriever(AppConfig *config, const tm& now) : now(now) {
    this->config = config;
}
