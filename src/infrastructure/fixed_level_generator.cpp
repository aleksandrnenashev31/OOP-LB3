#include "infrastructure/fixed_level_generator.hpp"

#define LEVEL_NUMBER 3

std::optional<GameLevel> FixedLevelGenerator::GetGameLevel(int level_number, ILogger& logger){
    if (level_number >= LEVEL_NUMBER) return std::nullopt;


    switch (level_number) {
    case 0:
        return GameLevel::LoadLevel("src/JSON_Game_Levels/ring.json", logger);
    case 1:
        return GameLevel::LoadLevel("src/JSON_Game_Levels/fortress.json", logger);
    case 2:
        return GameLevel::LoadLevel("src/JSON_Game_Levels/military_plant.json", logger);
    
    default:
        break;
    }

    return std::nullopt;
}