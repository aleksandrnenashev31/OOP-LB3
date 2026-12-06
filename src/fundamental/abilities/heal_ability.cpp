#include "heal_ability.hpp"
#include "fundamental/world/world.hpp"
#include "fundamental/entities/robot.hpp"

#include <algorithm>

HealAbility::HealAbility(int level) : level_(level){
    calcStats();
}

void HealAbility::update(){
    level_ = std::min(level_+1, max_level_);
    calcStats();
}

bool HealAbility::execute(class World& world, class Robot& caster, Position_t target){
    int heal_points = calcPower(caster.GetCurEnergy());
    bool need_spend_energy = (caster.GetCurHealth() < caster.GetMaxHealth());
    
    int remainder = heal_points - caster.GetMaxHealth() + caster.GetCurHealth();
    if (remainder > 0) {
        std::unique_ptr<Status>* s_shield = caster.FindStatus(StatusType::Shield);
        Shield* shield = (s_shield ? static_cast<Shield*>(s_shield->get()) : nullptr);
        int new_shield_power = remainder;
        if (shield) {
            new_shield_power = std::max(remainder, shield->GetPower());
            need_spend_energy += (new_shield_power != shield->GetPower());
        }
        

        caster.DeleteStatus(StatusType::Shield);
        caster.addStatus(std::make_unique<Shield>(new_shield_power));
    }
    
    if (need_spend_energy) caster.SpendEnergy(cost_);
    caster.Heal(heal_points);
    return need_spend_energy;
}

void HealAbility::calcStats(){
    level_ = std::clamp(level_, min_level_, max_level_);
    power_ = 50*level_;
    cost_ = std::max(100-10*level_, 10);
}


int HealAbility::calcPower(int energy){
    return power_* (std::min(1, energy/cost_));
}

AbilityTypes HealAbility::GetType() const {
    return type_;
}

std::unique_ptr<Ability> HealAbility::clone() const {
    return std::make_unique<HealAbility>(*this);
}
