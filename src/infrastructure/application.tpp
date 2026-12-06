#ifndef APPLICATION_TPP
#define APPLICATION_TPP

#include "application.hpp"

template <typename G>
void Application::RunLoadedGame(const std::string& game_path) {
    logger_->LogProgramInfo("Запуск игрового процесса.");
    Game<G> game = Game<G>(*logger_, game_path); 
    std::string path;
    
    bool is_playing = true;
    while (is_playing) {
        GameResult res = game.run_game(cfg_, render_, player_, ai_, input, *logger_);

        if (res == GameResult::Victory) {
            logger_->LogGameInfo("Все уровни партии пройдены.");
            render_.ShowVictoryMessage();
            is_playing = false;
        } else if (res == GameResult::Defeat) {
            logger_->LogGameInfo("Поражение игрока в партии.");
            render_.ShowDefeatMessage();
            is_playing = false;
        } else if (res == GameResult::Pause) {
            bool in_pause = true;
            while (in_pause) {
                render_.ShowPauseMenu();
                auto action = user.GetPauseAction();

                switch (action) {
                    case PauseAction::Resume:
                        logger_->LogProgramInfo("Продолжение игры.");
                        in_pause = false;
                        break;
                    case PauseAction::Save:
                        logger_->LogProgramInfo("Загрузка уровня из меню паузы.");
                        render_.ShowPathPrompt();
                        path = user.GetPath();
                        game.SaveGame(path, *logger_);
                        break;
                    case PauseAction::Load:
                        logger_->LogProgramInfo("Загрузка уровня из меню паузы.");
                        render_.ShowPathPrompt();
                        path = user.GetPath();
                        game.ReloadGame(path, cfg_, render_, player_, ai_, input, *logger_);
                        break;
                    case PauseAction::Exit:
                        logger_->LogProgramInfo("Выход в главное меню из паузы.");
                        return;
                }
            }
        } else if (res == GameResult::Save){
            logger_->LogProgramInfo("Сохранение уровня клавишей.");
            render_.ShowPathPrompt();
            path = user.GetPath();
            game.SaveGame(path, *logger_);
        } else if (res == GameResult::Load){
            logger_->LogProgramInfo("Загрузка уровня клавишей.");
            render_.ShowPathPrompt();
            path = user.GetPath();
            game.ReloadGame(path, cfg_, render_, player_, ai_, input, *logger_);
        }
    }
}

#endif