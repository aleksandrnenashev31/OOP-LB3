#ifndef APPLICATION_HPP
#define APPLICATION_HPP

#include "control/user.hpp"
#include "infrastructure/game.hpp"
#include "infrastructure/fixed_level_generator.hpp"
#include "infrastructure/random_level_generator.hpp"
#include "infrastructure/save_load_system.hpp"

#include "logger/logger.hpp"

class Application{
private:
    Renderer render_;
    Player player_;
    Ai ai_;
    User user;
    InputSystem input;

    SnapshotConfig cfg_;

    std::unique_ptr<ILogger> logger_;
    void RecreateLogger(int levels, bool split_files);
    int current_log_levels_ = 15;
    bool current_split_files_ = false;

    template <typename G>
    void RunLoadedGame(const std::string& path = "");

public:
    Application(const std::string& config_path = "keyboard.txt");
    void Run();
};

#include "infrastructure/application.tpp"

#endif