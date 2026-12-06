#ifndef WORLD_HPP
#define WORLD_HPP

#include <variant>
#include "game_field.hpp"
#include "registry.hpp"
#include "fundamental/entities/robot.hpp"
#include "render/snapshot.hpp"
#include "dictionaries/robot_type.hpp"
#include "dictionaries/faction_type.hpp"
#include "dictionaries/terrain_type.hpp"
#include "render/robot_data_container.hpp"
#include "snapshot_config.hpp"
#include "render/factory_data_container.hpp"
#include "fundamental/world/interfaces/field_and_movement_interface.hpp"

class World : public fieldAndMovementInterface{
private:
    Registry registry_;
    GameField field_;
public:
    bool SpawnRobot(int level, bool is_enemy_atr, bool is_playable_atr, Position_t position);
    void SpawnFactory(int level, bool is_enemy_atr, int creation_frequency, Position_t coords);
    void FactoryAction(Factory& factory, bool is_playable_robots);
    void AtEndOfRound();
    World(int x_field_size, int y_field_size, bool generate_random);
    GameField& GetField() {return field_;};
    Registry& GetRegistry() {return registry_;};
    void BuildWall(Position_t coords);
    Entity* getEntityAtCoord(Position_t coord);
    
    virtual bool cellByCoordIsPassable(Position_t coord) override;
    virtual bool haveEntityAtCoord(Position_t coord) override;
};

#endif