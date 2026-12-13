#include "logger.hpp"

#include <ctime>
#include <format>
#include <fstream>
#include <filesystem>

void Logger::log(LoggerEnum status, const std::string& message) {
    std::filesystem::create_directories("logs");
    std::ofstream logFile(std::format("logs/log-{}.txt", formatFilename()), std::ios::app);

    // TODO: logMode filtering logic

    if (!logFile.is_open()) {
        std::cerr << "Failed to open log file." << std::endl;
        return;
    }

    logFile << formatMessage(status, message) << std::endl;
    logFile.close();
}

std::string Logger::formatFilename() {
    time_t t = time(nullptr);
    tm* timePtr = localtime(&t);
    char buffer[80];
    strftime(buffer, sizeof(buffer), "%d-%m-%Y", timePtr);
    return buffer;
}

std::string Logger::formatMessage(LoggerEnum status, const std::string& message) {
    time_t t = time(nullptr);
    tm* timePtr = localtime(&t);
    char buffer[100];
    strftime(buffer, sizeof(buffer), "%d-%m-%Y %H:%M:%S", timePtr);

    return std::format("[{}] [{}]: {}", buffer, toString(status), message);
}

std::string Logger::toString(LoggerEnum status) {
    switch (status) {
        case LoggerEnum::DEBUG:     return "DEBUG";
        case LoggerEnum::INFO:      return "INFO";
        case LoggerEnum::WARNING:   return "WARNING";
        case LoggerEnum::ERROR:     return "ERROR";
        case LoggerEnum::FATAL:     return "FATAL";
    }

    return "UNKNOWN";
}

Logger& Logger::getInstance() {
    static Logger instance;
    return instance;
}

void Logger::setLogMode(LoggerEnum& logMode) {
    this->logMode = logMode;
}

void Logger::debug(const std::string& message) {
    log(LoggerEnum::DEBUG, message);
}

void Logger::info(const std::string& message) {
    log(LoggerEnum::INFO, message);
}

void Logger::warning(const std::string& message) {
    log(LoggerEnum::WARNING, message);
}

void Logger::error(const std::string& message) {
    log(LoggerEnum::ERROR, message);
}

void Logger::fatal(const std::string& message) {
    log(LoggerEnum::FATAL, message);
}