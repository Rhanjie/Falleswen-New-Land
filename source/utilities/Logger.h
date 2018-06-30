#ifndef IZOGAME_LOGGER_H
#define IZOGAME_LOGGER_H

#include <iostream>

class Logger {
public:
    static void info(std::string message);

    Logger(const Logger&) = delete;
    Logger& operator = (const Logger&) = delete;

private:
    Logger(){}

    static Logger& instance;

    const std::string INFO_HEADER = "[INFO] ";
};

#endif //IZOGAME_LOGGER_H
