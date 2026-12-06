#ifndef RANDOM_LEVEL_GENERATOR_HPP
#define RANDOM_LEVEL_GENERATOR_HPP

#include "infrastructure/level_generator.hpp"

template <int LevelsNumber>
class RandomLevelGenerator : public LevelGenerator{
public:
    virtual std::optional<GameLevel> GetGameLevel(int level_number, ILogger& logger) override;
};

#include "infrastructure/random_level_generator.tpp"

#endif