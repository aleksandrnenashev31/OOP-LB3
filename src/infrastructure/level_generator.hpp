#ifndef LEVEL_GENERATOR_HPP
#define LEVEL_GENERATOR_HPP

#include "infrastructure/game_level.hpp"
#include <optional>

class LevelGenerator{
public:
    virtual std::optional<GameLevel> GetGameLevel(int level_number, ILogger& logger) = 0;

    virtual ~LevelGenerator() = default;
};



#endif