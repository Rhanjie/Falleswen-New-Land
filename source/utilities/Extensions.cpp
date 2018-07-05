#include "Extensions.h"

std::string getCurrentDate(const std::string& format) {
    auto currentDate = std::chrono::system_clock::now();
    std::time_t currentTime = std::chrono::system_clock::to_time_t(currentDate);

    std::stringstream stream;
    stream << std::put_time(std::localtime(&currentTime), format.c_str());

    return stream.str();
}
