#ifndef RENDER_TILE_HPP
#define RENDER_TILE_HPP

#include <variant>
#include <optional>
#include <vector>
#include "dictionaries/robot_type.hpp"
#include "dictionaries/faction_type.hpp"
#include "dictionaries/terrain_type.hpp"
#include "position.hpp"
#include "robot_data_container.hpp"
#include "factory_data_container.hpp"
#include "render/item_container.hpp"

class RenderTile{
private:
    std::optional<TerrainType> terrain_; 
    std::optional<int> inaccessibility_info_;
    std::optional<std::variant<RobotDataContainer, FactoryDataContainer>> entityData_;
    std::vector<StatusContainer> tile_statuses;
    std::optional<ItemContainer> item;
public:
    RenderTile(TerrainType terrain, int inaccessibility);
    RenderTile() {};
    void AddEntity(std::variant<RobotDataContainer, FactoryDataContainer> cont);
    void AddStatus(StatusContainer cont);
    void AddItem(std::optional<ItemContainer> cont) {item = cont;};
    std::vector<StatusContainer>& getStatuses() {return tile_statuses;};
    bool CheckTerrain() {return terrain_.has_value();};
    std::optional<std::variant<RobotDataContainer, FactoryDataContainer>>& GetData() {return entityData_;};
    std::optional<TerrainType> GetTerrainType() const {return terrain_;};
    std::optional<int> GetInaccessibilityInfo() {return inaccessibility_info_;};
    std::optional<ItemContainer> GetItemContainer(){return item;};
};


#endif