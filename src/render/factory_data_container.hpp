#ifndef FABRIC_DATA_CONTAINER_HPP
#define FABRIC_DATA_CONTAINER_HPP

#include "dictionaries/faction_type.hpp"
#include "dictionaries/entity_angles.hpp"
#include "dictionaries/factory_type.hpp"
#include "position.hpp"

struct FactoryDataContainer{
    int level;

    FactionType robot_faction;   
    FactoryType type;
    
    int health;
    int max_health;

    Position_t entity_coords;
    Position_t real_coords;
    EntityAngles angle;
};


#endif