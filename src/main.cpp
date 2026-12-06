#include <ctime> 
#include "fundamental/entities/robot.hpp"
#include "fundamental/world/world.hpp"
#include "turn_manager/turn_manager.hpp"
#include "snapshot_config.hpp"
#include "infrastructure/save_load_system.hpp"
#include <memory>
#include "infrastructure/fixed_level_generator.hpp"
#include "infrastructure/application.hpp"
#include "control/user.hpp"

using namespace std::string_literals;

#define PATH_TO_KEYBOARD_CFG "src/keyboard.txt"

int main(){
    srand(time(nullptr)); 

    Application app = Application();
    app.Run();
} 