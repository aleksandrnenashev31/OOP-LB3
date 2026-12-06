#ifndef MOBILE_SINGLE_CHASSIS_HPP
#define MOBILE_SINGLE_CHASSIS_HPP

#include "fundamental/chassis/chassis.hpp"
#include <memory>

class MobileSingleChassis : public Chassis{
protected:
    MobileSingleChassis(Position_t coord) : Chassis(coord){};
public:
    static std::unique_ptr<MobileSingleChassis> makeMobileSingleChassis(class World& world, Position_t coord);
    virtual MovementResult move(class allowingMovementWorld& world, Position_t coord);
};

#endif