#ifndef AI_HPP
#define AI_HPP

#include "fundamental/world/world.hpp"
#include "logger/logger.hpp"

class Ai{
public:
    void Action(World& world, Robot& robot, ILogger& logger);
};

#endif
