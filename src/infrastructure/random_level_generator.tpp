#include "infrastructure/random_level_generator.hpp"
#include <exception>

#define DEFAULT_NUMBER_OF_ENEMIES 3
#define FACTORY_COOLDOWN 10
#define PLAYER_COORD {2, 2}

template <int LevelsNumber>
std::optional<GameLevel> RandomLevelGenerator<LevelsNumber>::GetGameLevel(int level_number, ILogger& logger) {
    if (LevelsNumber != -1 && level_number >= LevelsNumber) {
        return std::nullopt;
    }

    World world(WORLD_SIZE, WORLD_SIZE, true);

    Cell* cell = world.GetField().GetCell(PLAYER_COORD);
    if (!cell) {
        throw std::runtime_error("По какой-то причине клетки {2, 2} для игрока нет");
    }
    cell->SetPassable(true);
    world.SpawnRobot(10, false, true, {2, 2});

    for (int i = 0; i < DEFAULT_NUMBER_OF_ENEMIES + level_number; i++) {
        world.SpawnRobot(level_number + 1, true, false, {rand() % WORLD_SIZE, rand() % WORLD_SIZE});
    }

    for (int i = 0; i < level_number / 2; i++) {
        int cooldown = FACTORY_COOLDOWN - level_number;
        if (cooldown < 1) cooldown = 1;
        world.SpawnFactory(level_number + 1, true, cooldown, {rand() % WORLD_SIZE, rand() % WORLD_SIZE});
    }

    for (int y = 0; y < WORLD_SIZE; y++) {
        for (int x = 0; x < WORLD_SIZE; x++) {
            cell = world.GetField().GetCell({x, y});
            if (!cell) continue;
            cell->AddInaccessibility(level_number * 3);
        }
    }

    LevelGeneratorsTypes gen_type = (LevelsNumber == -1) ? LevelGeneratorsTypes::Infinite : LevelGeneratorsTypes::Random_5;
    return GameLevel(std::move(world), -1, level_number, gen_type);
}
