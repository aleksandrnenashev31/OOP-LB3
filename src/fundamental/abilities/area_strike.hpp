#ifndef AREA_STRIKE_HPP
#define AREA_STRIKE_HPP

#include "ability.hpp"

class AreaStrike : public Ability {
protected:
    int level_;
    int damage_;
    int cost_;
    int radius_;
    const int min_level_ = 1;
    const int max_level_ = 15; 

    const AbilityTypes type_ = AbilityTypes::AREA_STRIKE;

    void calcStats();
    int calcDamage(int energy);

public:
    AreaStrike(int level);
    virtual bool execute(class World& world, class Robot& caster, Position_t target) override;
    virtual int getLevel() const override {return level_;};
    virtual AbilityTypes GetType() const override;
    virtual void update() override;
    std::unique_ptr<Ability> clone() const override;
    virtual int GetAbilityCost() override {return cost_;};
};

#endif