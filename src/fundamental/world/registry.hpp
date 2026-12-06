#ifndef REGISTRY_HPP
#define REGISTRY_HPP

#include <vector>
#include "fundamental/entities/entity.hpp"
#include "fundamental/entities/robot.hpp"
#include "fundamental/entities/factory.hpp"

#define ID_NUMBER 1000

class Registry{
private:
    std::vector<std::unique_ptr<Robot>> robots_list_;
    std::vector<std::unique_ptr<Factory>> factory_list_;

    bool occupied_robot_id[ID_NUMBER];

    template <typename T>
    void RemoveDeadType();
    template <typename T>
    bool ContainEnemiesType();
    template <typename T>
    bool ContainAlliesType();

    std::vector<std::unique_ptr<Robot>>& GetVector(Robot* r) {return robots_list_;};
    std::vector<std::unique_ptr<Factory>>& GetVector(Factory* f) {return factory_list_;};
public:
    Entity* AtCoords(Position_t coords);

    bool ContainEnemies();
    bool ContainAllies();
    bool ContainPlayable();

    void RemoveDeadEntities();
    
    void ResetRobotsStaminaAndEnergy();
    std::vector<Entity*> GetEntitiesAtRectangle(Position_t center, int hor_axis, int ver_axis);
    Robot* GetFirstPlayableRobot();

    void PutEntity(std::unique_ptr<Robot> robot);
    void PutEntity(std::unique_ptr<Factory> factory);

    std::vector<Robot*> GetRobotsPtrList();
    std::vector<Factory*> GetFactoriesPtrList();

    std::optional<int> GetUniqueID();
    bool id_is_unique(int id) {return occupied_robot_id[id] == false;};
};

#endif