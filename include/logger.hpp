#pragma once

#include <iostream>
#include <string>
#include <ctime>
#include <iomanip>

namespace logger {

inline void log(const std::string& level,
                const std::string& message) {
    std::time_t now = std::time(nullptr);

    std::clog << "["
              << std::put_time(std::gmtime(&now),
                               "%Y-%m-%d %H:%M:%S")
              << " UTC] "
              << "[" << level << "] "
              << message << std::endl;
}

inline void info(const std::string& message) {
    log("INFO", message);
}

inline void error(const std::string& message) {
    log("ERROR", message);
}

}
