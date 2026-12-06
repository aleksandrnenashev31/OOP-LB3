#include "infrastructure/application.hpp"

#define LOGGET_PATH "src/logger/game_log"

void Application::Run() {
    logger_->LogProgramInfo("Запуск приложения.");

    bool is_running = true;

    if (input.IsDefaultConfig()) {
        render_.ShowDefaultKeyboardMSG();
        logger_->LogProgramError("Ошибка конфигурации: файл управления не найден или некорректен. Загружены клавиши по умолчанию.");
    }

    while (is_running) {
        render_.ShowMainMenu();
        MenuAction action = user.GetMenuAction();

        switch (action) {
            case MenuAction::Exit:
                logger_->LogProgramInfo("Пользователь вышел из игры через главное меню.");
                is_running = false;
                break;

            case MenuAction::NewGame: {
                logger_->LogProgramInfo("Выбрано меню выбора игры.");
                render_.ShowGameModeSelectionMenu();
                GameModeAction mode = user.GetGameModeAction();

                switch (mode) {
                    case GameModeAction::Fixed:
                        logger_->LogProgramInfo("Выбран режим: Фиксированные уровни.");
                        RunLoadedGame<FixedLevelGenerator>();
                        break;
                    case GameModeAction::Random5:
                        logger_->LogProgramInfo("Выбран режим: Случайные (5) уровни.");
                        RunLoadedGame<RandomLevelGenerator<5>>();
                        break;
                    case GameModeAction::Infinite:
                        logger_->LogProgramInfo("Выбран режим: Бесконечные уровни.");
                        RunLoadedGame<RandomLevelGenerator<-1>>();
                        break;
                    case GameModeAction::Back:
                        logger_->LogProgramInfo("Отмена выбора режима, возврат в главное меню.");
                        break;
                }
                break;
            }
            case MenuAction::LoadGame: {
                logger_->LogProgramInfo("Запрошена загрузка игры из главного меню.");
                render_.ShowPathPrompt();
                const std::string path = user.GetPath();

                logger_->LogProgramInfo("Попытка загрузки файла: " + path);

                SaveLoadSystem sl;
                std::optional<LevelGeneratorsTypes> gen = sl.LoadGenType(path, *logger_);
                if (!gen) {
                    logger_->LogProgramError("Ошибка загрузки: файл не найден или поврежден.");
                    render_.ShowError("Не удалось загрузить игру: файл не найден или поврежден.");
                    break;
                }
                
                logger_->LogProgramInfo("Тип генератора успешно определен.");

                switch (*gen) {
                    case LevelGeneratorsTypes::Fixed: 
                        RunLoadedGame<FixedLevelGenerator>(path); 
                        break;
                    case LevelGeneratorsTypes::Random_5: 
                        RunLoadedGame<RandomLevelGenerator<5>>(path); 
                        break;
                    case LevelGeneratorsTypes::Infinite: 
                        RunLoadedGame<RandomLevelGenerator<-1>>(path); 
                        break;
                }
                break;
            }
            case MenuAction::ConfigureLogging: {
                logger_->LogProgramInfo("Открыто меню настройки логирования.");
                while (true) {
                    render_.ShowLoggingMenu(current_log_levels_, current_split_files_);
                    
                    char choice = user.GetLoggingMenuAction();
                    
                    if (choice == '1') current_log_levels_ ^= 1; // Переключаем биты
                    if (choice == '2') current_log_levels_ ^= 2;
                    if (choice == '3') current_log_levels_ ^= 4;
                    if (choice == '4') current_log_levels_ ^= 8;
                    if (choice == '5') current_split_files_ = !current_split_files_;
                    
                    if (choice == '0') {
                        RecreateLogger(current_log_levels_, current_split_files_);
                        logger_->LogProgramInfo("Применены новые настройки логирования.");
                        break;
                    }
                }
                break;
            }
        }
        
    }
}

Application::Application(const std::string& config_path) : input(config_path), user(input) {
    logger_ = std::make_unique<Logger<false>>(
        static_cast<int>(LogLevel::ProgramInfo) | static_cast<int>(LogLevel::GameInfo) |
        static_cast<int>(LogLevel::ProgramError) | static_cast<int>(LogLevel::GameError),
        LOGGET_PATH
    );
}

void Application::RecreateLogger(int levels, bool split_files) {
    if (split_files) {
        logger_ = std::make_unique<Logger<true>>(levels, LOGGET_PATH);
    } else {
        logger_ = std::make_unique<Logger<false>>(levels, LOGGET_PATH);
    }
}