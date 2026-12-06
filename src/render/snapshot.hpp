#ifndef SNAPSHOT_HPP
#define SNAPSHOT_HPP

#include <vector>
#include <variant>
#include "fundamental/entities/robot.hpp"
#include "fundamental/world/cell.hpp"
#include "position.hpp"
#include "render_tile.hpp"
#include "dictionaries/robot_type.hpp"
#include "dictionaries/faction_type.hpp"
#include "robot_data_container.hpp"
#include "factory_data_container.hpp"
#include "snapshot_config.hpp"

class Snapshot{
private:
    std::vector<std::vector<RenderTile>> window_;
    Position_t camera_center_coords_;
    std::optional<Position_t> active_robot_position_;
    void CalculateActiveRobotPosition(Position_t center, Position_t robot_coords);
public:
    const int window_height;
    const int window_width;
    Snapshot(Position_t camera_center_coords_, Position_t active_robot_coords, SnapshotConfig cfg);
    void SetRenderTile(RenderTile tile, Position_t window_position);  
    RenderTile* GetRenderTile(Position_t position);
    void AddEntityOnTile(std::variant<RobotDataContainer, FactoryDataContainer> data, Position_t window_position);
    std::optional<Position_t> GetActiveRobotPosition() {return active_robot_position_;};
    std::optional<RobotDataContainer> GetActiveRobotData();
};

#endif