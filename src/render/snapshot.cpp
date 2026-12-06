#include "render/snapshot.hpp"

#include <stdexcept>

#define WINDOW_OVERFLOW "An invalid window_ size was specified."
#define NO_ACTIVE_ROBOT_DATA "Active robot not found at the coordinates."

Snapshot::Snapshot(Position_t camera_center_coords_, Position_t active_robot_coords, SnapshotConfig cfg) :
        window_height(cfg.window_height), window_width(cfg.window_width){
    window_.resize(window_height);
    for (int i = 0; i < window_height; i++) window_[i].resize(window_height);
    CalculateActiveRobotPosition(camera_center_coords_, active_robot_coords);
}   

void Snapshot::SetRenderTile(RenderTile tile, Position_t window_position){
    window_[window_position.y][window_position.x] = tile;
}

RenderTile* Snapshot::GetRenderTile(Position_t position){
    if (position.x < 0 && position.y < 0 && position.x >= window_height && position.y >= window_height) return nullptr;
    return &window_[position.y][position.x];
}

void Snapshot::AddEntityOnTile(std::variant<RobotDataContainer, FactoryDataContainer> data, Position_t window_position){
    RenderTile* tile = GetRenderTile(window_position);
    if (tile && tile->CheckTerrain()){
        tile->AddEntity(data);
    }
}

std::optional<RobotDataContainer> Snapshot::GetActiveRobotData() {
    if (active_robot_position_) {
        RenderTile* tile = GetRenderTile(active_robot_position_.value());
        std::optional<std::variant<RobotDataContainer, FactoryDataContainer>>& data = tile->GetData();
        if (data){
            
        }
    }
    return std::nullopt;
}

void Snapshot::CalculateActiveRobotPosition(Position_t center, Position_t robot_coords){
    Position_t tmp_pos = (Position_t) {robot_coords.x-center.x+window_width/2, robot_coords.y-center.y+window_height/2};
    if (tmp_pos.InArea({0, 0}, {window_width, window_height})){
        active_robot_position_ = tmp_pos;
    }
}



