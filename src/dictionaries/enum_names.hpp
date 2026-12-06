#ifndef ENUM_NAMES_HPP
#define ENUM_NAMES_HPP

#include <string>
#include "faction_type.hpp"
#include "robot_type.hpp"
#include "terrain_type.hpp"
#include "fundamental/inventory/item_types.hpp"

class EnumNames{
public:
    std::string FactionToStr(FactionType faction);
    std::string TypeToStr(RobotType type);
    std::string TerrainToStr(TerrainType terrain);
    std::string ItemTypeToStr(ItemTypes type);
};

#endif