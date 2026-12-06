#ifndef RANGED_STRIKE_HPP
#define RANGED_STRIKE_HPP

#include "ability.hpp"

class RangedStrike : public Ability {
protected:
    int level_;
    int damage_;
    int cost_;
    int radius_;
    const int min_level_ = 1;
    const int max_level_ = 15; 

    const AbilityTypes type_ = AbilityTypes::RANGED_STRIKE;

    void calcStats();
    int calcDamage(int energy);

public:
    RangedStrike(int level);
    virtual bool execute(class World& world, class Robot& caster, Position_t target) override;
    virtual AbilityTypes GetType() const override;
    virtual int getLevel() const override {return level_;};
    virtual void update() override;
    virtual int GetAbilityCost() override {return cost_;};

    std::unique_ptr<Ability> clone() const override;
};

#endif