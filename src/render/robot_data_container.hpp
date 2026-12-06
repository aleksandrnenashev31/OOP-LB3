#ifndef ROBOT_DATA_CONTAINER_HPP
#define ROBOT_DATA_CONTAINER_HPP

#include "dictionaries/robot_type.hpp"
#include "dictionaries/faction_type.hpp"
#include "render/status_container.hpp"
#include "position.hpp"
#include <array>
#include "render/item_container.hpp"

struct RobotDataContainer{
    int level;

    FactionType robot_faction; 

    RobotType robot_type;

    int health;
    int max_health;

    int attack;
    int attack_cost;

    int energy;
    int max_energy;

    int stamina;

    int exp;
    int exp_to_advance;

    Position_t coords;

    int cost_upgrade_ability;
    std::array<int, 4> ARHT_levels;

    std::vector<StatusContainer> statuses;
    std::vector<ItemContainer> items;
};


#endif