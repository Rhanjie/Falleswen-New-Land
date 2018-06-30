#ifndef IZOGAME_LOGGER_H
#define IZOGAME_LOGGER_H

#include <iostream>

class Logger {
public:
    static void info(std::string message);
    static void debug(std::string message);
    static void warning(std::string message);
    static void error(std::string message);

    Logger(const Logger&) = delete;
    Logger& operator = (const Logger&) = delete;

private:
    Logger(){}

    void displayMessage(const std::string& prefix, const std::string& message);
    //TODO: Not implemented yet
    void saveMessageToFile(){};

    static Logger& instance;

    const std::string INFO_PREFIX       = "[INFO]  : ";
    const std::string DEBUG_PREFIX      = "[DEBUG] : ";
    const std::string WARNING_PREFIX    = "[WARN]  : ";
    const std::string ERROR_PREFIX      = "[ERROR] : ";
};

#endif //IZOGAME_LOGGER_H
