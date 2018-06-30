#include "Logger.h"

void Logger::info(std::string message) {
    static Logger instance;

    std::cout << instance.INFO_HEADER << message << std::endl;
}