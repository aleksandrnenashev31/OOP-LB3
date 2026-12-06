#ifndef STATUS_CONTAINER_HPP
#define STATUS_CONTAINER_HPP

#include "optional"
#include "fundamental/statuses/status_types.hpp"
#include <string>
#include <optional>
#include <sstream>

class StatusContainer{
private:
    std::optional<StatusType> type;
    std::optional<int> power;
    std::optional<int> duration;
public:
    StatusContainer(StatusType type, int power, int duration) : type(type), power(power), duration(duration){};
    StatusContainer(StatusType type, int power): type(type), power(power){};
    StatusContainer(StatusType type): type(type){};
    StatusContainer(){};

    std::optional<StatusType> GetType(){return type;};
    std::optional<int> GetPower(){return power;};
    std::optional<int> GetDuration(){return duration;};

    std::string StatusContToString();

    void ResetPower(){if (power) power.reset();}; 
};

#endif