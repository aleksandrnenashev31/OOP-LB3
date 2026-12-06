#include <stdexcept>
#include "fundamental/world/world.hpp"

World::World(int x_field_size, int y_field_size, bool generate_random) : field_(x_field_size, y_field_size, generate_random){

}

bool World::cellByCoordIsPassable(Position_t coord){
    if (!field_.InBounds(coord)) return false;
    return field_.GetCell(coord)->IsPassable() && !getEntityAtCoord(coord);
}

Entity* World::getEntityAtCoord(Position_t coord){
    return registry_.AtCoords(coord);
}

bool World::haveEntityAtCoord(Position_t coord){
    Entity* entity = getEntityAtCoord(coord);
    if (!entity) return false;
    return true;
}

bool World::SpawnRobot(int level, bool is_enemy_atr, bool is_playable_atr, Position_t coords){
    std::unique_ptr<Robot> robot = Robot::makeRobot(*this, level, is_enemy_atr, is_playable_atr, coords); 
    if (!robot) return false;

    registry_.PutEntity(std::move(robot));
    return true;
}

void World::SpawnFactory(int level, bool is_enemy_atr, int creation_frequency, Position_t coords){
    std::unique_ptr<Factory> factory = Factory::makeFactory(*this, level, is_enemy_atr, creation_frequency, coords);
    if (!factory) return;
    registry_.PutEntity(std::move(factory));
}

// частично смешання логика, спавнить должна сама фабрика
void World::FactoryAction(Factory& factory, bool is_playable_robots){
    if (factory.ObtainPermission()){
        factory.ResetGen();
        while(std::optional<Position_t> spawn_coords = factory.GetRelativePosition()){
            if (SpawnRobot(factory.GetFactoryRobotLevel(), factory.IsEnemy(),
                is_playable_robots, spawn_coords.value()+factory.GetCoords())) break;
        }

    }
}

void World::AtEndOfRound(){
    registry_.RemoveDeadEntities();
    registry_.ResetRobotsStaminaAndEnergy();
}

void World::BuildWall(Position_t coords){
    Cell* cell = field_.GetCell(coords);
    if (!cell) return;
    cell->SetPassable(false);
}




