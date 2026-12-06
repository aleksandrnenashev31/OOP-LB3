#ifndef GAME_HPP
#define GAME_HPP

#include "infrastructure/game_level.hpp"
#include <optional>
#include "dictionaries/game_result.hpp"
#include "turn_manager/turn_manager.hpp"
#include "dictionaries/level_generators_types.hpp"
#include "infrastructure/input_system.hpp"
#include "logger/logger.hpp"

// Application -> Game   -> GameLevel
// Меню        -> Партия -> Уровень
template <typename G>
class Game{
    std::optional<GameLevel> current_level;
    std::optional<TurnManager> manager;
    G generator_;
    LevelGeneratorsTypes gen_type;

    void playerRobotReload(Robot* old_palyer, Robot* new_player);
public:
    Game<G>(ILogger& logger, const std::string& path_to_session = "");
    GameResult run_game(SnapshotConfig& cfg, Renderer& render, Player& player, Ai& ai, InputSystem& input, ILogger& logger);
    std::optional<GameLevel>& GetGameLevel() {return current_level;};

    void ReloadGame(const std::string& path_to_other_level, SnapshotConfig& cfg, Renderer& render, Player& player, Ai& ai, InputSystem& input, ILogger& logger);
    void SaveGame(const std::string path, ILogger& logger);
};

#include "infrastructure/game.tpp"

#endif