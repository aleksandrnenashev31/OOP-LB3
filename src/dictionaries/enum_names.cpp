#include "enum_names.hpp"


std::string EnumNames::FactionToStr(FactionType faction){
    switch (faction) {
    case FactionType::ally:
        return "Ally";    
    default:
        return "Enemy";
    }
}

std::string EnumNames::TypeToStr(RobotType type){
    switch (type) {
    case RobotType::dead:
        return "Dead"; 
    case RobotType::defective:
        return "Defective";
    default:
        return "Standard";
    }
}

std::string EnumNames::TerrainToStr(TerrainType terrain){
    switch (terrain) {
    case TerrainType::asphalt:
        return "Asphalt"; 
    case TerrainType::grass:
        return "Grass";
    case TerrainType::mire:
        return "Mire";
    case TerrainType::trail:
        return "Trail";
    case TerrainType::wall:
        return "Wall";
    default:
        return "";
    }
}

std::string EnumNames::ItemTypeToStr(ItemTypes type){
    switch (type) {
        case ItemTypes::EnergyPotion:
            return "Energy Potion"; 
        case ItemTypes::HealingPotion:
            return "Healing Potion"; 
        case ItemTypes::StrengthPotion:
            return "Strength Potion"; 
        default:
            return "";
        }
}