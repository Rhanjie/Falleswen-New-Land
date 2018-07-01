#ifndef IZOGAME_LOGGER_H
#define IZOGAME_LOGGER_H

#include <iostream>

class Logger {
public:
    static void info(std::string message);
    static void debug(std::string message);
    static void warning(std::string message);
    static void error(std::string message);

    static void setDebugMode(bool debugMode);

    Logger(const Logger&) = delete;
    Logger& operator = (const Logger&) = delete;

    static Logger& getInstance();

private:
    Logger(){}

    void displayMessage(const std::string& prefix, const std::string& message);
    void saveMessageToFile();

    bool debugMode = false;

    const std::string INFO_PREFIX       = "[INFO]  : ";
    const std::string DEBUG_PREFIX      = "[DEBUG] : ";
    const std::string WARNING_PREFIX    = "[WARN]  : ";
    const std::string ERROR_PREFIX      = "[ERROR] : ";
};

//bool Logger::debugMode = false;

#endif //IZOGAME_LOGGER_H
