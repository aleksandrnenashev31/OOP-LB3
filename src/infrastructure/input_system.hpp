#ifndef INPUT_SYSTEM_HPP
#define INPUT_SYSTEM_HPP

#include <map>
#include <string>
#include <set>
#include <iostream>
#include "infrastructure/game_command.hpp"

class InputSystem {
private:
    std::map<char, GameCommand> key_map_;
    bool is_default_config_ = false;

    void LoadDefaults();
    bool ParseFile(std::ifstream& f);
    bool IsValidConfig(const std::map<char, GameCommand>& temp_map);
    GameCommand StringToCommand(const std::string& str);

public:
    InputSystem(const std::string& config_path);
    
    char GetRawInput(); 
    std::string GetString();
    GameCommand GetCommand();
    char GetMenuInput();
    bool IsDefaultConfig() const { return is_default_config_; }
};


#endif