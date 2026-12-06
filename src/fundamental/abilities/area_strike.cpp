#include "area_strike.hpp"
#include "fundamental/world/world.hpp"
#include "fundamental/entities/robot.hpp"

#include <algorithm>

AreaStrike::AreaStrike(int level) : level_(level){
    calcStats();
}

void AreaStrike::update(){
    level_ = std::min(level_+1, max_level_);
    calcStats();
}

bool AreaStrike::execute(class World& world, class Robot& caster, Position_t target){
    Position_t caster_coord = caster.GetCoords();
    bool target_hit = false;

    for (int y = caster_coord.y-radius_; y <= caster_coord.y+radius_; y++){
        for (int x = caster_coord.x-radius_; x <= caster_coord.x+radius_; x++){
            if (!(abs(caster_coord.x-x)+abs(caster_coord.y-y) <= radius_)) continue;

            Entity* entity = world.getEntityAtCoord({x, y});
            if (!entity) continue;
            if (entity->IsEnemy() ^ caster.IsEnemy()) {
                entity->TakeDamage(calcDamage(caster.GetCurEnergy()));
                target_hit = true;
                
                if (Robot* rival = dynamic_cast<Robot*>(entity)){
                    rival->addStatus(StatusType::Overload);
                }
            }
        }
    }

    caster.SpendEnergy(cost_);
    return target_hit;
}

void AreaStrike::calcStats(){
    level_ = std::clamp(level_, min_level_, max_level_);
    damage_ = 10*level_;
    cost_ = std::max(100-10*level_, 10);
    radius_ = std::max(1, level_/3);
}

int AreaStrike::calcDamage(int energy){
    return damage_*energy/cost_;
}

AbilityTypes AreaStrike::GetType() const {
    return type_;
}

std::unique_ptr<Ability> AreaStrike::clone() const {
    return std::make_unique<AreaStrike>(*this);
}