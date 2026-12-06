#ifndef ABILITY_HPP
#define ABILITY_HPP

#include "position.hpp"
#include "ability_types.hpp"
#include <memory>

class Ability{
public:
    virtual void update() = 0;
    virtual bool execute(class World& world, class Robot& caster, Position_t target) = 0;
    virtual AbilityTypes GetType() const = 0;
    virtual int getLevel() const = 0;
    virtual int GetAbilityCost() = 0;

    virtual std::unique_ptr<Ability> clone() const = 0; 

    virtual ~Ability() = default; 
}; 

#endif
