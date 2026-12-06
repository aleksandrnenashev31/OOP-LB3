#ifndef USER_HPP
#define USER_HPP

#include "dictionaries/menu_actions.hpp"
#include "dictionaries/pause_actions.hpp"
#include "infrastructure/input_system.hpp"
#include "dictionaries/game_mode_action.hpp"
#include <string>

class User {
private:
    InputSystem& input_;
public:
    User(InputSystem& input) : input_(input) {}

    MenuAction GetMenuAction();
    GameModeAction GetGameModeAction();
    PauseAction GetPauseAction();
    std::string GetPath();
    char GetLoggingMenuAction(); 
};

#endif