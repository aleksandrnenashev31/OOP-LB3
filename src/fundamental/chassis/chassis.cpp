#include "fundamental/chassis/chassis.hpp"
#include "fundamental/world/world.hpp"

Chassis::Chassis(Position_t coord) {
    coordVec.push_back(coord);
};

Chassis::Chassis(std::vector<Position_t> coords) {
    for (auto c :coords){
        coordVec.push_back(c);
    }
};

std::unique_ptr<Chassis> Chassis::makeChassis(class World& world, Position_t coord){
    if (world.cellByCoordIsPassable(coord)) return std::unique_ptr<Chassis>(new Chassis(coord));
    return nullptr;
}
