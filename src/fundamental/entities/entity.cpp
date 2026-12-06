#include <algorithm>
#include "entity.hpp"

Entity::Entity(int level, bool is_enemy_atr, std::unique_ptr<Chassis> chassis) : chassis_(std::move(chassis)){
    this->level_ = level;
    faction_ = is_enemy_atr ? FactionType::enemy : FactionType::ally;
    CalculateCharacteristics();
    Heal(max_health_);
}

void Entity::CalculateCharacteristics(){
    max_health_ = 100 + 10*level_; 
    view_radius_ = 4;
    revard_ = 0;
}


void Entity::Heal(int value){
    SetCurHealth(std::clamp(cur_health_ + value, 0, max_health_));
}

void Entity::TakeDamage(int value){
    SetCurHealth(std::max(cur_health_-value, 0));
    if (HasNoHealth()) MarkDead();
}

void Entity::SetCurHealth(int value){
    cur_health_ = std::clamp(value, 0, max_health_);
    if (HasNoHealth()) MarkDead();
}

std::vector<Position_t> Entity::GetBoundingCoords(){
    return chassis_->getCoordVec();
}

void Entity::SetLevel(int level){
    level_ = level;
    CalculateCharacteristics();
}
