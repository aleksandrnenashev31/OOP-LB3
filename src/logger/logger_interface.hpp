#ifndef LOGGER_INTERFACE_HPP
#define LOGGER_INTERFACE_HPP

#include <string>

class ILogger {
public:
    virtual ~ILogger() = default;
    virtual void LogProgramInfo(const std::string& msg) = 0;
    virtual void LogGameInfo(const std::string& msg) = 0;
    virtual void LogProgramError(const std::string& msg) = 0;
    virtual void LogGameError(const std::string& msg) = 0;
};

#endif