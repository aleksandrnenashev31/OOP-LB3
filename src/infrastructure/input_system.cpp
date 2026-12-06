#include "input_system.hpp"
#include <fstream>

#ifdef _WIN32
#include <conio.h>
char InputSystem::GetRawInput() { 
    return _getch();
}
#else
#include <termios.h>
#include <unistd.h>
char InputSystem::GetRawInput() {
    char buf = 0;
    struct termios old = {0};
    
    if (tcgetattr(0, &old) < 0) return 0; 
    
    struct termios new_settings = old;
    new_settings.c_lflag &= ~ICANON; 
    new_settings.c_lflag &= ~ECHO; // - эхо
    
    if (tcsetattr(0, TCSANOW, &new_settings) < 0) return 0;
    
    if (read(0, &buf, 1) < 0) return 0;
    
    if (tcsetattr(0, TCSADRAIN, &old) < 0) return 0;
    
    return buf;
}
#endif

InputSystem::InputSystem(const std::string& config_path) {
    LoadDefaults();

    std::ifstream f(config_path);
    if (!f.is_open()) {
        is_default_config_ = true;
        return;
    }

    if (!ParseFile(f)) {
        is_default_config_ = true;
        LoadDefaults();
    }
}

bool InputSystem::ParseFile(std::ifstream& f) {
    std::map<char, GameCommand> temp_map;
    std::string cmd_str;
    std::string key_str;

    while (f >> cmd_str >> key_str) {
        GameCommand cmd = StringToCommand(cmd_str);
        if (cmd == GameCommand::None) return false;

        char key = 0;
        if (key_str == "ESC") key = 27;
        else if (key_str == "SPACE") key = ' ';
        else if (key_str.size() == 1) key = key_str[0];
        else return false;

        if (temp_map.count(key)) return false;
        temp_map[key] = cmd;
    }

    if (!IsValidConfig(temp_map)) return false;

    key_map_ = temp_map;
    return true;
}


bool InputSystem::IsValidConfig(const std::map<char, GameCommand>& temp_map) {
    std::set<GameCommand> required = {
        GameCommand::MoveUp, GameCommand::MoveDown, 
        GameCommand::MoveLeft, GameCommand::MoveRight, 
        GameCommand::UseAbility1, GameCommand::UseAbility2, 
        GameCommand::UseAbility3, GameCommand::UseAbility4,
        GameCommand::UseItem1, GameCommand::UseItem2, GameCommand::UseItem3,
        GameCommand::PickUpItem,
        GameCommand::CursorUp, GameCommand::CursorDown,
        GameCommand::CursorLeft, GameCommand::CursorRight,
        GameCommand::Confirm, GameCommand::Cancel,
        GameCommand::Pause, GameCommand::Load, GameCommand::Save, GameCommand::UpgradeMenu,
    };
    
    std::set<GameCommand> found;
    for (const auto& pair : temp_map) {
        if (found.count(pair.second)) return false; 
        found.insert(pair.second);
    }

    for (GameCommand cmd : required) {
        if (found.find(cmd) == found.end()) return false;
    }
    return true;
}

void InputSystem::LoadDefaults() {
    key_map_.clear();
    key_map_['w'] = GameCommand::MoveUp;
    key_map_['s'] = GameCommand::MoveDown;
    key_map_['a'] = GameCommand::MoveLeft;
    key_map_['d'] = GameCommand::MoveRight;
    key_map_['1'] = GameCommand::UseAbility1;
    key_map_['2'] = GameCommand::UseAbility2;
    key_map_['3'] = GameCommand::UseAbility3;
    key_map_['4'] = GameCommand::UseAbility4;
    key_map_['q'] = GameCommand::UseItem1;
    key_map_['e'] = GameCommand::UseItem2;
    key_map_['r'] = GameCommand::UseItem3;
    key_map_['z'] = GameCommand::PickUpItem;
    key_map_['i'] = GameCommand::CursorUp;
    key_map_['k'] = GameCommand::CursorDown;
    key_map_['j'] = GameCommand::CursorLeft;
    key_map_['l'] = GameCommand::CursorRight;
    key_map_['f'] = GameCommand::Confirm;
    key_map_['x'] = GameCommand::Cancel;
    key_map_['v'] = GameCommand::Load;
    key_map_['o'] = GameCommand::Save;
    key_map_['u'] = GameCommand::UpgradeMenu;
    key_map_[27]  = GameCommand::Pause; // esc
}

GameCommand InputSystem::StringToCommand(const std::string& str) {
    if (str == "UP") return GameCommand::MoveUp;
    if (str == "DOWN") return GameCommand::MoveDown;
    if (str == "LEFT") return GameCommand::MoveLeft;
    if (str == "RIGHT") return GameCommand::MoveRight;
    if (str == "ABILITY1") return GameCommand::UseAbility1;
    if (str == "ABILITY2") return GameCommand::UseAbility2;
    if (str == "ABILITY3") return GameCommand::UseAbility3;
    if (str == "ABILITY4") return GameCommand::UseAbility4;
    if (str == "ITEM1") return GameCommand::UseItem1;
    if (str == "ITEM2") return GameCommand::UseItem2;
    if (str == "ITEM3") return GameCommand::UseItem3;
    if (str == "PICKUP") return GameCommand::PickUpItem;
    if (str == "CURSOR_UP") return GameCommand::CursorUp;
    if (str == "CURSOR_DOWN") return GameCommand::CursorDown;
    if (str == "CURSOR_LEFT") return GameCommand::CursorLeft;
    if (str == "CURSOR_RIGHT") return GameCommand::CursorRight;
    if (str == "CONFIRM") return GameCommand::Confirm;
    if (str == "CANCEL") return GameCommand::Cancel;
    if (str == "PAUSE") return GameCommand::Pause;
    if (str == "LOAD") return GameCommand::Load;
    if (str == "SAVE") return GameCommand::Save;
    if (str == "UPGRADE_MENU") return GameCommand::UpgradeMenu;
    return GameCommand::None;
}

GameCommand InputSystem::GetCommand() {
    char key = GetRawInput();
    if (key_map_.count(key)) {
        return key_map_[key];
    }
    return GameCommand::None;
}

char InputSystem::GetMenuInput() {
    return GetRawInput(); 
}

std::string InputSystem::GetString() {
    std::string result;
    
    struct termios old = {0};
    if (tcgetattr(0, &old) < 0) return "";
    
    struct termios new_settings = old;
    new_settings.c_lflag &= ~ICANON; 
    new_settings.c_lflag &= ~ECHO; 
    tcsetattr(0, TCSANOW, &new_settings);

    while (true) {
        char c = 0;
        if (read(0, &c, 1) < 0) break;
        
        if (c == '\n' || c == '\r') {
            break;
        }
        if (c == 127 || c == 8) { // Backspace
            if (!result.empty()) {
                result.pop_back();
                std::cout << "\b \b" << std::flush; // Стираем символ с экрана
            }
        } 
        else if (c >= 32 && c <= 126) {
            result += c;
            std::cout << c << std::flush;
        }
    }
    
    tcsetattr(0, TCSADRAIN, &old);
    
    std::cout << '\n';
    return result;
}