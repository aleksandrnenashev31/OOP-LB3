#ifndef TURN_MANAGER_HPP
#define TURN_MANAGER_HPP

#include <optional>
#include <vector>
#include <algorithm>
#include "render/renderer.hpp"
#include "fundamental/entities/robot.hpp"
#include "control/player.hpp"
#include "control/ai.hpp"
#include "snapshot_config.hpp"
#include "render/snapshot_builder.hpp"
#include "infrastructure/game_level.hpp"
#include "dictionaries/robot_turn_result.hpp"
#include "dictionaries/turn_result.hpp"
#include "logger/logger.hpp"

class TurnManager{
private:
    GameLevel& level_;
    Renderer& render_;
    Player& player_;
    Ai& ai_;
    std::optional<Position_t> render_position_;
    Robot* active_robot_;
    std::vector<Robot*> robots_queue_;
    std::vector<Factory*> factory_queue_;
    SnapshotConfig& cfg_;
    World& world_;
    InputSystem& input_;
    ILogger& logger_;

    RobotTurnResult RunTurn(Robot& robot);
    void RefreshScreen();
    void MakeQueue();
    Robot* GetFirstAllyOrSomebody();
    Robot* GetFirstPlayable();

    static bool turnOrderCmpr(const Robot *a, const Robot *b);
public:
    TurnManager(GameLevel& level, SnapshotConfig& cfg, Renderer& render, Player& player, Ai& ai, InputSystem& input, ILogger& logger);
    TurnResult Run();
};



#endif