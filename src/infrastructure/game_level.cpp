#include "infrastructure/game_level.hpp"
#include "infrastructure/save_load_system.hpp"
#include <tuple>

GameLevel::GameLevel(World&& w, int last_id, int level, LevelGeneratorsTypes type)
    : world(std::move(w)), id_last_moved_robot(last_id), current_level(level), gen_type(type) {}

std::optional<GameLevel> GameLevel::LoadLevel(const std::string& path, ILogger& logger) {
    SaveLoadSystem sl;
    auto loaded = sl.Load(path, logger);
    if (!loaded) return std::nullopt;
    
    auto [w, last_id, level, type] = std::move(*loaded);
    return GameLevel(std::move(w), last_id, level, type);
}

bool GameLevel::Save(const std::string& path, ILogger& logger) {
    SaveLoadSystem sl;
    return sl.Save(world, id_last_moved_robot, current_level, gen_type, path, logger);
}
