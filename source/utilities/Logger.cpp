#include "Logger.h"

void Logger::info(std::string message) {
    static Logger instance;

    instance.displayMessage(instance.INFO_PREFIX, message);
}

void Logger::debug(std::string message) {
    static Logger instance;

    if (Logger::getInstance().debugMode)
        instance.displayMessage(instance.DEBUG_PREFIX, message);
}

void Logger::warning(std::string message) {
    static Logger instance;

    instance.displayMessage(instance.WARNING_PREFIX, message);
}

void Logger::error(std::string message) {
    static Logger instance;

    instance.displayMessage(instance.ERROR_PREFIX, message);
}

void Logger::displayMessage(const std::string& prefix, const std::string& message) {
    //TODO: Add colored messages

    std::cout << prefix << message << std::endl;
}

void Logger::saveMessageToFile() {
    //TODO: Not implemented yet
}

void Logger::setDebugMode(bool debugMode) {
    Logger::getInstance().debugMode = debugMode;
}

Logger &Logger::getInstance() {
    static Logger instance;

    return instance;
}
