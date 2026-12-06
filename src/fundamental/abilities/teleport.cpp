#include "teleport.hpp"
#include "fundamental/world/world.hpp"
#include "fundamental/entities/robot.hpp"

#include <algorithm>

Teleport::Teleport(int level) : level_(level){
    calcStats();
}

void Teleport::update(){
    level_ = std::min(level_+1, max_level_);
    calcStats();
}

bool Teleport::execute(class World& world, class Robot& caster, Position_t target){
    int tmp_radius = calcRadius(caster.GetCurEnergy());

    Position_t caster_coord = caster.GetCoords();
    if (!(abs(target.x)+abs(target.y) <= tmp_radius)) return false;
    if (!world.cellByCoordIsPassable(caster_coord+target)) return false;
    

    caster.SpendEnergy(cost_);
    caster.SetCoords(target+caster_coord);

    return true;
}

void Teleport::calcStats(){
    level_ = std::clamp(level_, min_level_, max_level_);
    cost_ = std::max(100-10*level_, 10);
    radius_ = 5 + level_/2;
}


int Teleport::calcRadius(int energy){
    return std::clamp(radius_*energy/cost_, 0, radius_);
}

AbilityTypes Teleport::GetType() const {
    return type_;
}

std::unique_ptr<Ability> Teleport::clone() const {
    return std::make_unique<Teleport>(*this);
}