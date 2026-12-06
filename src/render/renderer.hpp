#ifndef RENDERER_HPP
#define RENDERER_HPP

#include <vector>
#include <string>
#include <iostream>
#include <unordered_map>
#include <variant>
#include "render/snapshot.hpp"
#include "dictionaries/terrain_type.hpp"
#include "dictionaries/robot_type.hpp"
#include "cursor.hpp"
#include "dictionaries/entity_angles.hpp"
#include "str_utils.hpp"
#include "dictionaries/enum_names.hpp"
#include "render/render_mode.hpp"

class Renderer{
private:
    const std::unordered_map<TerrainType, std::string> terrain_chars_ = {
        {TerrainType::asphalt, "▓▓"},
        {TerrainType::trail, "░░"},
        {TerrainType::grass, "⨌⨌"},
        {TerrainType::mire, "~~"},
        {TerrainType::wall, "██"},
    };
    const std::unordered_map<FactionType, std::string> faction_color_ = {
        {FactionType::ally, "\033[32m"},
        {FactionType::enemy, "\033[31m"},
    };
    const std::unordered_map<RobotType, std::string> robot_chars_ = {
        {RobotType::standard, "┣☗"},
        {RobotType::defective, "┣☖"},
        {RobotType::dead, "▷♨"},
    };
    const std::unordered_map<EntityAngles, std::string> factory_angles_ = {
        {EntityAngles::BOTTOM_LEFT, "❱❰"},
        {EntityAngles::BOTTOM_RIGHT, "╂╂"},
        {EntityAngles::TOP_LEFT, "⛘⛘"},
        {EntityAngles::TOP_RIGHT, "⊂⊃"},
    };
    const std::string dead_factory_sym_ = "XX";
    const std::string cleanup_line_ = "\033[H\033[J\033[2K";  
    const std::string active_robot_color_ = "\033[36m";
    const std::string cursor_color_ = "\033[34m\033[100m";
    const std::string wall_color = "\033[33m";
    const std::string cursor_sym_ = "[]";
    const std::string empty_cell_char_ = "  ";
    const std::string reset_line_ = "\033[0m";
    const std::string status_sym = "▲▲";
    const std::string status_color = "\033[35m";
    const std::string item_sym = "@@";
    const std::string item_color = "\033[93m";
    std::vector<std::string> MakeOutput(Snapshot& snapshot);
    std::string MakeInfoStr(RenderTile* tile, std::string panel_name);
    std::string GetTerrainStr(Snapshot& snapshot, Position_t tile_position);
    void TileLogic(Snapshot snapshot, Position_t TilePosition, std::string& current_string);
    std::optional<Cursor> cursor_;
    StrUtils str_handler_;
    EnumNames enum_handler_;
    RenderMode mode = RenderMode::STANDARD;

    void filter_color_string(std::string& color_string);

public:
    Renderer();
    void Show(Snapshot& Snapshot);
    void SetCursor(Position_t position, int window_size) {cursor_ = Cursor(position, window_size);};
    std::optional<Cursor>& GetCursor() {return cursor_;};  
    void SetRenderMode(RenderMode mode) {this->mode = mode;};

    void ShowMainMenu();
    void ShowGameModeSelectionMenu();
    void ShowPauseMenu();
    void ShowVictoryMessage();
    void ShowDefeatMessage();

    void ShowError(const std::string& str);
    void ShowPathPrompt();
    void ShowDefaultKeyboardMSG();
    void ShowUpgradeMenu(int cost);
    void ShowLoggingMenu(int current_levels, bool split_files);
};

#endif 