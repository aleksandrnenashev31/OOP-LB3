#ifndef PLAYER_HPP
#define PLAYER_HPP

#include "fundamental/world/world.hpp"
#include "render/renderer.hpp"
#include "dictionaries/action_result.hpp"
#include "infrastructure/game_command.hpp" 
#include "infrastructure/input_system.hpp"
#include "logger/logger.hpp"
#include <charconv>

class Player {
private:
    bool is_targeting_ = false;
    bool is_upgrading_ = false;
    GameCommand active_action_ = GameCommand::None;

    void ApplyAbility(World& world, Robot& robot, GameCommand cmd, Position_t target, ILogger& logger);

public:
    ActionResult Action(World& world, Robot& robot, Renderer& render, InputSystem& input, SnapshotConfig& cfg, ILogger& logger);
};

#endif