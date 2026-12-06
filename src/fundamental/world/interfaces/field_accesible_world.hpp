#ifndef FIELD_ACCESIBLE_WORLD_HPP
#define FIELD_ACCESIBLE_WORLD_HPP

#include "fundamental/world/game_field.hpp"
#include "fundamental/entities/entity.hpp"
#include "position.hpp"

class fieldAccessibleWorld{
public:
    virtual GameField& GetField() = 0;
    virtual Entity* getEntityAtCoord(Position_t coord) = 0;
};

#endif