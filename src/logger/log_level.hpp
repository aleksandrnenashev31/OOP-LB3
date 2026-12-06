#ifndef LOG_LEVEL_HPP
#define LOG_LEVEL_HPP


enum class LogLevel {
    None         = 0,
    ProgramInfo  = 1 << 0, // 1
    GameInfo     = 1 << 1, // 2
    ProgramError = 1 << 2, // 4
    GameError    = 1 << 3  // 8
};

inline LogLevel operator|(LogLevel a, LogLevel b) {
    return static_cast<LogLevel>(static_cast<int>(a) | static_cast<int>(b));
}

#endif
