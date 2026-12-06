#include "registry.hpp"
#include <type_traits>

Entity* Registry::AtCoords(Position_t position){
    for (auto& robot : robots_list_){
        if (robot->GetCoords() == position) {
            return robot.get();
        }
    }
    for (auto& factory : factory_list_){
        for (Position_t c : factory->GetBoundingCoords()){
            if (c == position) return factory.get();
        }
    }
    return nullptr;
}

void Registry::PutEntity(std::unique_ptr<Robot> robot){ 
    GetVector((Robot*) nullptr).push_back(std::move(robot));
}

void Registry::PutEntity(std::unique_ptr<Factory> factory){ 
    GetVector((Factory*) nullptr).push_back(std::move(factory));
}

template <typename T>
bool Registry::ContainEnemiesType(){
    std::vector<std::unique_ptr<T>>& list = GetVector((T*) nullptr);
    for (auto& entity : list){
        if (entity->IsEnemy()) {
            return true;
        }
    }
    return false;
}

bool Registry::ContainEnemies(){ 
    bool result = false;
    result = ContainEnemiesType<Robot>();
    if (result) return result;
    result = ContainEnemiesType<Factory>();
    return result;
}

template <typename T>
bool Registry::ContainAlliesType(){
    std::vector<std::unique_ptr<T>>& list = GetVector((T*) nullptr);
    for (auto& entity : list){
        if (entity->IsAlly()) {
            return true;
        }
    }
    return false;
}

bool Registry::ContainAllies(){
    bool result = false;
    result = ContainAlliesType<Robot>();
    if (result) return result;
    result = ContainAlliesType<Factory>();
    return result;
}

bool Registry::ContainPlayable(){
    for (auto& robot : robots_list_){
        if (robot->IsPlayable()) {
            return true;
        }
    }
    return false;
}

template <typename T>  
void Registry::RemoveDeadType(){
    std::vector<std::unique_ptr<T>>& list = GetVector((T*) nullptr); 
    auto it_r = list.begin();
    while (it_r != list.end()){
        if ((*it_r)->HasNoHealth()){
            if constexpr (std::is_same_v<T, Robot>) { occupied_robot_id[(*it_r)->GetID()] = false; }



            it_r = list.erase(it_r);
        } else it_r++;
    }
}
void Registry::RemoveDeadEntities(){
    RemoveDeadType<Robot>();
    RemoveDeadType<Factory>();
}

void Registry::ResetRobotsStaminaAndEnergy(){
    for (auto& robot : robots_list_){
        robot->ResetStamina();
        robot->ResetEnergy();
    }
}

std::vector<Entity*> Registry::GetEntitiesAtRectangle(Position_t center, int hor_axis, int ver_axis){
    std::vector<Entity*> result;
    Position_t axis_vector = {hor_axis, ver_axis};
    for (auto& robot : robots_list_){
        Position_t robot_pos = robot->GetCoords();
        if (robot_pos.InArea(center-axis_vector, center+axis_vector)) result.push_back(robot.get());
    }
    for (auto& factory : factory_list_){
        Position_t factory_pos = factory->GetCoords();
        if (factory_pos.InArea(center-axis_vector-1, center+axis_vector)) result.push_back(factory.get());
    }
    return result;
}

Robot* Registry::GetFirstPlayableRobot(){
    for (auto& robot : robots_list_){
        if (robot->IsPlayable()) return robot.get();
    }
    return nullptr;
}

std::vector<Robot*> Registry::GetRobotsPtrList(){
    std::vector<Robot*> result;
    for (auto& robot : robots_list_){
        result.push_back(robot.get());
    } 
    return result;
}

std::vector<Factory*> Registry::GetFactoriesPtrList(){
    std::vector<Factory*> result;
    for (auto& factory : factory_list_){
        result.push_back(factory.get());
    } 
    return result;
}

std::optional<int> Registry::GetUniqueID(){
    for (int i = 0; i < ID_NUMBER; i++){
        if (!occupied_robot_id[i]){ 
            occupied_robot_id[i] = true;
            return i;
        }
    }
    return std::nullopt;
}

