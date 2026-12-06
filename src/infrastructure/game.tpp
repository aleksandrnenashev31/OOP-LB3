#include "infrastructure/game.hpp"

template <typename G>
Game<G>::Game(ILogger& logger, const std::string& path_to_session){
    if (path_to_session != "") current_level = GameLevel::LoadLevel(path_to_session, logger);
    if (!current_level){
        current_level = generator_.GetGameLevel(0, logger); 
    }
}

template <typename G>
GameResult Game<G>::run_game(SnapshotConfig& cfg, Renderer& render, Player& player, Ai& ai, InputSystem& input, ILogger& logger){
    Robot* old_player_ptr;
    Robot* new_player_ptr;

    logger.LogGameInfo("Инициализация уровня. Индекс: " + std::to_string(current_level->GetCurrentLevel()));

    if (current_level) manager.emplace(TurnManager(current_level.value(), cfg, render, player, ai, input, logger));

    TurnResult result;
    while (current_level){
        result = manager.value().Run();
        if (result == TurnResult::Pause) return GameResult::Pause;
        if (result == TurnResult::Defeat) {
            logger.LogGameInfo("Игрок потерпел поражение.");
            return GameResult::Defeat;
        }
        if (result == TurnResult::Exception) return GameResult::Exception;
        if (result == TurnResult::Load) return GameResult::Load;
        if (result == TurnResult::Save) return GameResult::Save;

            
        int next_level_idx = current_level->GetCurrentLevel() + 1;
        logger.LogGameInfo("Переход на следующий уровень. Индекс: " + std::to_string(next_level_idx));
        auto next_level_opt = generator_.GetGameLevel(next_level_idx, logger);
        
        if (!next_level_opt) {
            logger.LogGameInfo("Все уровни пройдены.");
            return GameResult::Victory;
        }
        
        old_player_ptr = current_level->GetWorld().GetRegistry().GetFirstPlayableRobot();
        if (!old_player_ptr) return GameResult::Defeat;
        Robot* new_player = next_level_opt->GetWorld().GetRegistry().GetFirstPlayableRobot();
        playerRobotReload(old_player_ptr, new_player);

        logger.LogGameInfo("Уровень пройден. Переход на следующий уровень. Индекс: " + std::to_string(next_level_idx));
        
        current_level = std::move(*next_level_opt);
        manager.emplace(TurnManager(current_level.value(), cfg, render, player, ai, input, logger));
    }

    return GameResult::Victory;
}

template <typename G>
void Game<G>::playerRobotReload(Robot* old_palyer, Robot* new_player){
    if (new_player) {
        new_player->SetLevel(old_palyer->GetLevel());
        new_player->SetCurExp(old_palyer->GetCurExp());
        new_player->SetCurHealth(old_palyer->GetCurHealth());
        new_player->CopyAbilitiesFrom(*old_palyer);
        
        new_player->ResetEnergy();
        new_player->ClearStatuses();
    }
}

template <typename G>
void Game<G>::ReloadGame(const std::string& path_to_other_level, SnapshotConfig& cfg, Renderer& render, Player& player, Ai& ai, InputSystem& input, ILogger& logger) {
    logger.LogProgramInfo("Попытка загрузки уровня из файла: " + path_to_other_level);
    
    std::optional<GameLevel> tmp_level = GameLevel::LoadLevel(path_to_other_level, logger);
    if (!tmp_level) {
        render.ShowError("Не удалось загрузить уровень");
        logger.LogProgramError("Ошибка загрузки уровня: файл не найден или поврежден.");
        return;
    }
    if (current_level && tmp_level->GetGenType() != current_level->GetGenType()) {
        render.ShowError("Попытка загрузить сохранение другого генератора");
        logger.LogProgramError("Ошибка загрузки: тип генератора в файле не совпадает с текущим.");
        return;
    }

    current_level = std::move(tmp_level);
    manager.emplace(current_level.value(), cfg, render, player, ai, input, logger);
    logger.LogProgramInfo("Уровень успешно перезагружен.");
}

template <typename G>
void Game<G>::SaveGame(const std::string path, ILogger& logger){
    logger.LogProgramInfo("Сохранение текущего уровня в файл: " + path);
    if (current_level) {
        if(current_level.value().Save(path, logger)) {
            logger.LogProgramInfo("Уровень успешно сохранен.");
        } else {
            logger.LogProgramError("Ошибка сохранения уровня.");
        }
    }
}