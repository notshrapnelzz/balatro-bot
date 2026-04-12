#pragma once
#include <iostream>
#include <string>

#if defined(_MSC_VER)
#define FUNC_NAME __FUNCSIG__
#else
#define FUNC_NAME __PRETTY_FUNCTION__
#endif

#define logMsg(msg) Logger::_logMsg(FUNC_NAME, msg)
#define logErr(msg) Logger::_logErr(FUNC_NAME, msg)
#define logWarn(msg) Logger::_logWarn(FUNC_NAME, msg)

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