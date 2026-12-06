#include "fundamental/chassis/mobile_single_chassis.hpp"
#include "fundamental/world/world.hpp"

MovementResult MobileSingleChassis::move(class allowingMovementWorld& world, Position_t coord){
    if (world.cellByCoordIsPassable(coord)){
        setCoord(coord);
        return MovementResult::MOVED;
    } else if (world.haveEntityAtCoord(coord)){
        return MovementResult::ENTITY;
    }
    return MovementResult::STOPPED;
}

std::unique_ptr<MobileSingleChassis> MobileSingleChassis::makeMobileSingleChassis(class World& world, Position_t coord){
    if (world.cellByCoordIsPassable(coord)) return std::unique_ptr<MobileSingleChassis>(new MobileSingleChassis(coord));
    return nullptr;
}

