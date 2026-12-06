#ifndef FIXED_LEVEL_GENERATOR_HPP
#define FIXED_LEVEL_GENERATOR_HPP

#include "infrastructure/game_level.hpp"
#include "infrastructure/level_generator.hpp"
#include <optional>

class FixedLevelGenerator : public LevelGenerator{
public:
    virtual std::optional<GameLevel> GetGameLevel(int level_number, ILogger& logger) override;
};

#endif