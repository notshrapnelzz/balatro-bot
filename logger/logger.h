#pragma once
#include <iostream>
#include <string>

#define logMsg(msg) Logger::_logMsg(__PRETTY_FUNCTION__, msg)
#define logErr(msg) Logger::_logErr(__PRETTY_FUNCTION__, msg)
#define logWarn(msg) Logger::_logWarn(__PRETTY_FUNCTION__, msg)

class Logger {
public:
    template<typename T>
    static void _logMsg(const std::string& funcName, const T& message) {
        std::cout << "[INFO]  [" << funcName << "] " << message << std::endl;
    }
    static void _logErr(const std::string& funcName, const std::string& message) {
        std::cout << "[SEVERE]  [" << funcName << "] " << message << std::endl;
    }
    static void _logWarn(const std::string& funcName, const std::string& message) {
        std::cout << "[WARN]  [" << funcName << "] " << message << std::endl;
    }
};