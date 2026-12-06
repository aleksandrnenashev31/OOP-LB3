#ifndef LOGGER_HPP
#define LOGGER_HPP

#include <fstream>
#include <string>
#include <chrono>
#include <iomanip>
#include <sstream>
#include "logger/log_level.hpp"
#include "logger/logger_interface.hpp"

template <bool SplitFiles>
class Logger : public ILogger {
private:
    int active_levels_;
    std::ofstream info_file_;
    std::ofstream error_file_;

    std::string GetCurrentTime();
    void WriteLog(LogLevel level, const std::string& msg);

public:
    Logger(int levels, const std::string& filename = "game_log");
    ~Logger();

    void LogProgramInfo(const std::string& msg);
    void LogGameInfo(const std::string& msg);
    void LogProgramError(const std::string& msg);
    void LogGameError(const std::string& msg);
};

#include "logger.tpp"

#endif