#ifndef SNAPSHOT_BUILDER_HPP
#define SNAPSHOT_BUILDER_HPP

#include <optional>
#include <variant>
#include <stdexcept>
#include "fundamental/world/world.hpp"
#include "render/status_container.hpp"
#include "fundamental/statuses/strength.hpp"
#include "position.hpp"

class SnapshotBuilder{
    std::variant<RobotDataContainer, FactoryDataContainer> make_entity_data_(Entity* entity, Position_t real_coords);
    std::vector<StatusContainer> GetStatusContainers(Robot* robot);
    std::vector<ItemContainer> GetItemContainers(Robot* robot);


    void transferStatusesToTile(RenderTile& tile, Cell& cell);
public:
    Snapshot Build(World& world, Position_t camera_coords, Robot* active_robot, SnapshotConfig cfg);
};


#endif