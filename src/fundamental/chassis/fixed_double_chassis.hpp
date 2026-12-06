#ifndef DIXED_DOUBLE_CHASSIS_HPP
#define DIXED_DOUBLE_CHASSIS_HPP

#include "fundamental/chassis/chassis.hpp"
#include <memory>
#include <vector>

class FixedDoubleChassis : public Chassis{
protected:
    FixedDoubleChassis(std::vector<Position_t> coord) : Chassis(coord){};

public:
    static std::unique_ptr<FixedDoubleChassis> makeFixedDoubleChassis(class World& world, Position_t left_bottom_coord);
};

#endif