#ifndef TELEPORT_HPP
#define TELEPORT_HPP

#include "ability.hpp"

class Teleport : public Ability {
protected:
    int level_;
    int radius_;
    int cost_;
    const int min_level_ = 1;
    const int max_level_ = 5; 

    const AbilityTypes type_ = AbilityTypes::TELEPORT;

    void calcStats();
    int calcRadius(int energy);

public:
    Teleport(int level);
    virtual bool execute(class World& world, class Robot& caster, Position_t target) override;
    virtual AbilityTypes GetType() const override;
    virtual int getLevel() const override {return level_;};
    virtual void update() override;
    virtual int GetAbilityCost() override {return cost_;};

    std::unique_ptr<Ability> clone() const override;
};

#endif