#include "render_tile.hpp"

RenderTile::RenderTile(TerrainType terrain, int inaccessibility){
    this->terrain_ = terrain; 
    inaccessibility_info_ = inaccessibility;
}

void RenderTile::AddEntity(std::variant<RobotDataContainer, FactoryDataContainer> cont){
    this->entityData_ = cont;
}

void RenderTile::AddStatus(StatusContainer cont){
    tile_statuses.push_back(cont);
}
