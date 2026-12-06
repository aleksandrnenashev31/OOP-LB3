#include "fundamental/chassis/fixed_double_chassis.hpp"
#include "fundamental/world/world.hpp"

std::unique_ptr<FixedDoubleChassis> FixedDoubleChassis::makeFixedDoubleChassis(class World& world, Position_t left_bottom_coord){
    Position_t positions[] = {{0, 0}, {0, 1}, {1, 0}, {1, 1}};
    std::vector<Position_t> real_coord;
    for (Position_t c : positions){
        if (!world.cellByCoordIsPassable(left_bottom_coord+c)) return nullptr;
        real_coord.push_back(left_bottom_coord+c);
    }

    return std::unique_ptr<FixedDoubleChassis>(new FixedDoubleChassis(real_coord));
}