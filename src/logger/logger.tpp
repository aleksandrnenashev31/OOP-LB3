#ifndef LOGGER_TPP
#define LOGGER_TPP

#include "logger.hpp"

template <bool SplitFiles>
std::string Logger<SplitFiles>::GetCurrentTime() {
    auto now = std::chrono::system_clock::now();
    std::time_t now_c = std::chrono::system_clock::to_time_t(now);
    std::tm tm = *std::localtime(&now_c);
    std::ostringstream oss;
    oss << "[" << std::put_time(&tm, "%Y-%m-%d %H:%M:%S") << "] ";
    return oss.str();
}

template <bool SplitFiles>
void Logger<SplitFiles>::WriteLog(LogLevel level, const std::string& msg) {
    if (!(active_levels_ & static_cast<int>(level))) return;

    std::string prefix = GetCurrentTime();
    bool is_error = (level == LogLevel::ProgramError || level == LogLevel::GameError);
    
    std::string level_str;
    if (level == LogLevel::ProgramInfo)  level_str = "[PROGRAM INFO] ";
    if (level == LogLevel::GameInfo)     level_str = "[GAME INFO] ";
    if (level == LogLevel::ProgramError) level_str = "[PROGRAM ERROR] ";
    if (level == LogLevel::GameError)    level_str = "[GAME ERROR] ";

    if constexpr (SplitFiles) {
        if (is_error) {
            if (error_file_.is_open()) error_file_ << prefix << level_str << msg << std::endl;
        } else {
            if (info_file_.is_open()) info_file_ << prefix << level_str << msg << std::endl;
        }
    } else {
        if (info_file_.is_open()) info_file_ << prefix << level_str << msg << std::endl;
    }
}

template <bool SplitFiles>
Logger<SplitFiles>::Logger(int levels, const std::string& filename) : active_levels_(levels) {
    if constexpr (SplitFiles) {
        info_file_.open(filename + "_info.log", std::ios::app);
        error_file_.open(filename + "_error.log", std::ios::app);
    } else {
        info_file_.open(filename + ".log", std::ios::app);
    }
}

template <bool SplitFiles>
Logger<SplitFiles>::~Logger() {
    if (info_file_.is_open()) info_file_.close();
    if (error_file_.is_open()) error_file_.close();
}

template <bool SplitFiles>
void Logger<SplitFiles>::LogProgramInfo(const std::string& msg) { 
    WriteLog(LogLevel::ProgramInfo, msg); 
}

template <bool SplitFiles>
void Logger<SplitFiles>::LogGameInfo(const std::string& msg) { 
    WriteLog(LogLevel::GameInfo, msg); 
}

template <bool SplitFiles>
void Logger<SplitFiles>::LogProgramError(const std::string& msg) { 
    WriteLog(LogLevel::ProgramError, msg); 
}

template <bool SplitFiles>
void Logger<SplitFiles>::LogGameError(const std::string& msg) { 
    WriteLog(LogLevel::GameError, msg); 
}

#endif