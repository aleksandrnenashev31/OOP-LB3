#ifndef CHASSIS_HPP
#define CHASSIS_HPP

#include "position.hpp"
#include "fundamental/chassis/movement_result.hpp"
#include <vector>
#include <memory>

class Chassis{
protected:
    std::vector<Position_t> coordVec;
    Chassis(Position_t coord);
    Chassis(std::vector<Position_t> coords);
public:
    static std::unique_ptr<Chassis> makeChassis(class World& world, Position_t coord);

    Position_t getCoord() {return coordVec.at(0);};
    std::vector<Position_t> getCoordVec() {return coordVec;};
    void setCoord(Position_t coord) {coordVec.at(0) = coord;};
    
    virtual ~Chassis() = default;
};

#endif