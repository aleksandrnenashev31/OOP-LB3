#ifndef HEAL_ABILITY_HPP
#define HEAL_ABILITY_HPP

#include "ability.hpp"

class HealAbility : public Ability {
protected:
    int level_;
    int power_;
    int cost_;
    const int min_level_ = 1;
    const int max_level_ = 15; 

    const AbilityTypes type_ = AbilityTypes::HEAL;

    void calcStats();
    int calcPower(int energy);

public:
    HealAbility(int level);
    virtual bool execute(class World& world, class Robot& caster, Position_t target) override;
    virtual AbilityTypes GetType() const override;
    virtual int getLevel() const override {return level_;};
    virtual void update() override;
    virtual int GetAbilityCost() override {return cost_;};

    std::unique_ptr<Ability> clone() const override;
};

#endif