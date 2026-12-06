#include "fundamental/inventory/healing_potion.hpp"
#include "fundamental/entities/robot.hpp"

void HealingPotion::use(class Robot& owner){
    owner.Heal(power);
}