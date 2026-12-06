#ifndef ALLOWING_MOVEMENT_WORLD_HPP
#define ALLOWING_MOVEMENT_WORLD_HPP

#include "position.hpp"

class allowingMovementWorld{
public:
    virtual bool cellByCoordIsPassable(Position_t coord) = 0;
    virtual bool haveEntityAtCoord(Position_t coord) = 0;
};

#endif