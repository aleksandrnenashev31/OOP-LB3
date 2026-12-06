#include "ranged_strike.hpp"
#include "fundamental/world/world.hpp"
#include "fundamental/entities/robot.hpp"

#include <algorithm>

RangedStrike::RangedStrike(int level) : level_(level){
    calcStats();
}

void RangedStrike::update(){
    level_ = std::min(level_+1, max_level_);
    calcStats();
}

bool RangedStrike::execute(class World& world, class Robot& caster, Position_t target){
    Position_t caster_coord = caster.GetCoords();
    if (!(abs(caster_coord.x-target.x)+abs(caster_coord.y-target.y) <= radius_))  return false;


    Entity* entity = world.getEntityAtCoord(target+caster_coord);
    if (!entity)  return false;
    if (!(entity->IsEnemy() ^ caster.IsEnemy())) return false;
    
    caster.SpendEnergy(cost_);
    entity->TakeDamage(calcDamage(caster.GetCurEnergy()));

    if (Robot* rival = dynamic_cast<Robot*>(entity)){
        rival->addStatus(StatusType::Burning);
    }
    
    return true;
}

void RangedStrike::calcStats(){
    level_ = std::clamp(level_, min_level_, max_level_);
    damage_ = 20*level_;
    cost_ = std::max(100-10*level_, 10);
    radius_ = std::max(3, level_/2);
}


int RangedStrike::calcDamage(int energy){
    return damage_*energy/cost_;
}

AbilityTypes RangedStrike::GetType() const {
    return type_;
}

std::unique_ptr<Ability> RangedStrike::clone() const {
    return std::make_unique<RangedStrike>(*this);
}