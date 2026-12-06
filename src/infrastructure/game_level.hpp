#ifndef GAME_LEVEL_HPP
#define GAME_LEVEL_HPP

#include <optional>
#include <string>
#include "fundamental/world/world.hpp"
#include "dictionaries/level_generators_types.hpp"
#include "logger/logger.hpp"

#define WORLD_SIZE 20

class GameLevel {
private:
    World world;
    int id_last_moved_robot;   // -1 = обработчик ходов определит сам
    int current_level;
    LevelGeneratorsTypes gen_type;
    
public:
    GameLevel(World&& w, int last_id, int level, LevelGeneratorsTypes type);
    static std::optional<GameLevel> LoadLevel(const std::string& path, ILogger& logger);
    bool Save(const std::string& path, ILogger& logger);

    World& GetWorld() { return world; }
    const World& GetWorld() const { return world; }
    int GetLastMovedRobotId() const { return id_last_moved_robot; }
    void SetLastMovedRobotId(int id) { id_last_moved_robot = id; }
    
    int GetCurrentLevel() const { return current_level; }
    void SetCurrentLevel(int level) { current_level = level; }
    void IncrementLevel() { current_level++; }
    LevelGeneratorsTypes GetGenType() {return gen_type;};
};

#endif