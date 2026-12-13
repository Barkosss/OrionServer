#pragma once

#include <iostream>

enum LoggerEnum {
    DEBUG = 0,
    INFO = 1,
    WARNING = 2,
    ERROR = 3,
    FATAL = 4
};

class Logger {
private:
    LoggerEnum logMode;

    void log(LoggerEnum status, const std::string& message);
    std::string formatFilename();
    std::string formatMessage(LoggerEnum status, const std::string& message);
    std::string toString(LoggerEnum status);

public:
    static Logger& getInstance();
    void setLogMode(LoggerEnum& logMode);

    void debug(const std::string& message);
    void info(const std::string& message);
    void warning(const std::string& message);
    void error(const std::string& message);
    void fatal(const std::string& message);
};
