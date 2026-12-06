#include <optional>
#include <sstream>
#include <stdexcept>
#include <algorithm>
#include "render/renderer.hpp"

#define ENDL '\n'

void Renderer::Show(Snapshot& snapshot){
    std::cout << cleanup_line_;
    std::vector<std::string> render_vector = MakeOutput(snapshot);
    
    std::optional<Position_t> active_position = snapshot.GetActiveRobotPosition();
    if (active_position){
        RenderTile* tile = snapshot.GetRenderTile(active_position.value());
        if (tile){
            std::string active_str = MakeInfoStr(tile, "Active Robot Panel");
            std::vector<std::string> active_panel = str_handler_.StringToPanel(active_str);
            str_handler_.ConcatPanels(render_vector, active_panel, snapshot.window_height);
        }
    }
    if (cursor_){
        Cursor cur_cursor = cursor_.value();
        Position_t cursor_position  = cur_cursor.GetPosition();
        if (cursor_ && !(active_position == cursor_position)){
            RenderTile* cursor_tile = snapshot.GetRenderTile(cursor_position);
            if (cursor_tile){
                std::string info_str = MakeInfoStr(cursor_tile, "Cursor Panel");
                std::vector<std::string> info_panel = str_handler_.StringToPanel(info_str);
                str_handler_.ConcatPanels(render_vector, info_panel, snapshot.window_height);
            }
        }

    }

    for (auto it = render_vector.begin(); it != render_vector.end(); it++){
        std::cout << *it << '\n';
    }
}

std::vector<std::string> Renderer::MakeOutput(Snapshot& snapshot){  
    std::vector<std::string> result;
    std::string current_string = "";
    for (int y = 0; y < snapshot.window_height; y++){
        for (int x = 0; x < snapshot.window_width; x++){
            TileLogic(snapshot, {x, y}, current_string);
        }
        result.push_back(current_string);
        current_string = "";
    }
    std::reverse(result.begin(), result.end());
    return result;
}

void Renderer::TileLogic(Snapshot snapshot, Position_t tile_position, std::string& current_string){
    std::optional<Position_t> active_robot_position = snapshot.GetActiveRobotPosition();
    RenderTile* tile = snapshot.GetRenderTile(tile_position);
    if (!tile) return;
    
    std::optional<std::variant<RobotDataContainer, FactoryDataContainer>> data = tile->GetData();
    std::string color;
    std::string sym;
    
    if (tile->CheckTerrain()) {
        sym = terrain_chars_.at(tile->GetTerrainType().value());
        if (tile->GetTerrainType().value() == TerrainType::wall) color = wall_color;
    } else sym = empty_cell_char_;

    std::vector<StatusContainer>& tile_statuses = tile->getStatuses();
    if (!tile_statuses.empty() && tile->GetTerrainType() != TerrainType::wall){
        sym = status_sym;
        color = status_color;
    }

    std::optional<ItemContainer> cont = tile->GetItemContainer();
    if (cont && tile->GetTerrainType() != TerrainType::wall){
        sym = item_sym;
        color = item_color;
    }

    if (data) {
        if (RobotDataContainer* robot_data = std::get_if<RobotDataContainer>(&data.value())){
            color = faction_color_.at(robot_data->robot_faction);
            sym = robot_chars_.at(robot_data->robot_type);
        } else if (FactoryDataContainer* factory_data = std::get_if<FactoryDataContainer>(&data.value())){
            color = faction_color_.at(factory_data->robot_faction);
            if (factory_data->type == FactoryType::dead) sym = dead_factory_sym_;
            else sym = factory_angles_.at(factory_data->angle);
        }
        
    }

    if (active_robot_position && (Position_t) tile_position == active_robot_position){
        color = active_robot_color_;
    }

    if (cursor_){
        Position_t cursor_position = cursor_.value().GetPosition();
        if (cursor_position == tile_position && active_robot_position != cursor_position){
            color = cursor_color_;
            if (!tile->CheckTerrain()) sym = cursor_sym_;
        }  
    }   
    filter_color_string(color);
    current_string.append(color);
    current_string.append(sym);
    current_string.append(reset_line_);
}

void Renderer::filter_color_string(std::string& color_string){
    if (mode == RenderMode::ENEMIES && color_string != faction_color_.at(FactionType::enemy)) color_string = "";
    if (mode == RenderMode::STATUSES && color_string != status_color) color_string = "";
    if (mode == RenderMode::WALLS && color_string != wall_color) color_string = "";
}


std::string Renderer::MakeInfoStr(RenderTile* tile, std::string panel_name){
    std::stringstream info;
    info << panel_name << ENDL;
    std::optional<std::variant<RobotDataContainer, FactoryDataContainer>>& data = tile->GetData();
    if (data){
        if (RobotDataContainer* robot_data = std::get_if<RobotDataContainer>(&data.value())){
            info << 
            "Level: " << robot_data->level << ENDL <<
            "Faction: " << enum_handler_.FactionToStr(robot_data->robot_faction) << ENDL <<
            "Type: " << enum_handler_.TypeToStr(robot_data->robot_type) << ENDL <<
            "Health: " << robot_data->health << "/" << robot_data->max_health << ENDL << 
            "Attack: " << robot_data->attack << ENDL <<
            "Cost of attack: " << robot_data->attack_cost << ENDL <<
            "Energy: " << robot_data->energy << "/" << robot_data->max_energy << ENDL <<
            "Stamina: " << robot_data->stamina << ENDL <<
            "Exp: " << robot_data->exp << "/" << robot_data->exp_to_advance << ENDL <<
            "Coords: x=" << robot_data->coords.x << " y=" << robot_data->coords.y << ENDL << ENDL <<
            
            "Upgrade Ability Cost: " << robot_data-> cost_upgrade_ability << ENDL <<
            "Ability        : Level" << ENDL <<
            "Area Strike    : " << robot_data->ARHT_levels[0] << ENDL <<
            "Ranged Strike  : " << robot_data->ARHT_levels[1] << ENDL <<
            "Heal           : " << robot_data->ARHT_levels[2] << ENDL << 
            "Teleport       : " << robot_data->ARHT_levels[3] << ENDL << ENDL <<

            "Statuses       : power : duration" << ENDL;
            for (auto status_cont : robot_data->statuses){
                info << status_cont.StatusContToString() << ENDL;
            }
            info << ENDL <<

            "Inventory Items:" << ENDL;
            for (auto item : robot_data->items){
                info << enum_handler_.ItemTypeToStr(item.GetType()) << ENDL;
            }
            info << ENDL;


        } else if (FactoryDataContainer* factoryData = std::get_if<FactoryDataContainer>(&data.value())){
            info << 
            "Level: " << factoryData->level << ENDL <<
            "Faction: " << enum_handler_.FactionToStr(factoryData->robot_faction) << ENDL <<
            "Health: " << factoryData->health << "/" << factoryData->max_health << ENDL <<
            "Coords: x=" << factoryData->real_coords.x << " y=" << factoryData->real_coords.y << ENDL << ENDL; 
        }
    }
    
    std::optional<TerrainType> terrain = tile->GetTerrainType();
    std::optional<int> inaccessibility = tile->GetInaccessibilityInfo();
    if (terrain && inaccessibility) {
        info << "Terrain type: " << enum_handler_.TerrainToStr(terrain.value());
        if (terrain.value() != TerrainType::wall) info << " (" << inaccessibility.value() << ")";
        info << ENDL << ENDL;

        std::vector<StatusContainer>& tile_statuses = tile->getStatuses();
        if (!tile_statuses.empty()) info << "Cell Status : Power : Duration:" << ENDL;
        for (auto s : tile_statuses){
            info << s.StatusContToString() << ENDL;
        }

        std::optional<ItemContainer> cont = tile->GetItemContainer();
        if (cont){
            info << "Cell Item:" << ENDL;
            info << enum_handler_.ItemTypeToStr(cont.value().GetType()) << ENDL;
        }
    }
    
    return info.str();
}

std::string Renderer::GetTerrainStr(Snapshot& snapshot, Position_t tile_position){
    std::optional<TerrainType> terrain = snapshot.GetRenderTile(tile_position)->GetTerrainType();
    std::string terrain_str = terrain.has_value() ? enum_handler_.TerrainToStr(terrain.value()) : "";
    return terrain_str;
}




Renderer::Renderer(){};


void Renderer::ShowMainMenu(){
    std::stringstream output;
    output << "=== ГЛАВНОЕ МЕНЮ ===" << ENDL;
    output << "[1] Новая игра" << ENDL;
    output << "[2] Загрузить игру" << ENDL;
    output << "[3] Настройка логгирования" << ENDL;
    output << "[0] Выход" << ENDL << ENDL;
    output << "* используйте цифры для выбора действия";
    std::cout << output.str() << std::endl;
}

void Renderer::ShowGameModeSelectionMenu(){
    std::stringstream output;
    output << "=== ВЫБОР РЕЖИМА ===" << ENDL;
    output << "[1] Фиксированные уровни (Кампания)" << ENDL;
    output << "[2] Случайные уровни (5 уровней)" << ENDL;
    output << "[3] Бесконечный режим" << ENDL;
    output << "[0] Выход" << ENDL;
    std::cout << output.str() << std::endl;
}

void Renderer::ShowError(const std::string& str){
    std::cout << "[ОШИБКА]" << str << std::endl;
}

void Renderer::ShowPauseMenu(){
    std::stringstream output;
    output << "=== ПАУЗА ===" << ENDL;
    output << "[1] Продолжить" << ENDL;
    output << "[2] Сохранить" << ENDL;
    output << "[3] Загрузить игру" << ENDL;
    output << "[0] Выйти в меню" << ENDL;
    std::cout << output.str() << std::endl;
}

void Renderer::ShowVictoryMessage(){
    std::stringstream output;
    output << "=== ПОБЕДА ===" << ENDL;
    output << "Вы прошли все уровни! Поздравляем." << ENDL;
    std::cout << output.str() << std::endl;
}

void Renderer::ShowDefeatMessage(){
    std::stringstream output;
    output << "=== ПОРАЖЕНИЕ ===" << ENDL;
    output << "Союзные роботы уничтожены. Игра окончена." << ENDL;
    std::cout << output.str() << std::endl;
}

void Renderer::ShowPathPrompt() {
    std::cout << "Введите путь к файлу: " << std::endl;
}

void Renderer::ShowDefaultKeyboardMSG(){
    std::cout << "Ошибка конфигурационного файла раскладки. Установлена раскладка по умолчанию\n";
}

void Renderer::ShowUpgradeMenu(int cost){
    std::cout << "Цена улучшения: " << cost << std::endl;
}

void Renderer::ShowLoggingMenu(int current_levels, bool split_files) {
    std::cout << cleanup_line_;

    std::stringstream output;
    
    output << "=== НАСТРОЙКА ЛОГИРОВАНИЯ ===" << ENDL;
    output << "Нажимайте цифры для переключения (Вкл/Выкл):" << ENDL << ENDL;
    
    output << ((current_levels & 1) ? "[X] " : "[ ] ") << "1. Информация о программе" << ENDL;
    output << ((current_levels & 2) ? "[X] " : "[ ] ") << "2. Информация об игре" << ENDL;
    output << ((current_levels & 4) ? "[X] " : "[ ] ") << "3. Ошибки программы" << ENDL;
    output << ((current_levels & 8) ? "[X] " : "[ ] ") << "4. Ошибки игры" << ENDL << ENDL;

    output << (split_files ? "[X] " : "[ ] ") << "5. Разделять логи на info и error файлы" << ENDL << ENDL;
    output << "[0] Сохранить и выйти" << ENDL;
    
    std::cout << output.str() << std::endl;
}