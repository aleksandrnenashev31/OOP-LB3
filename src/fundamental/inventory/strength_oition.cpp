#include "fundamental/inventory/strength_potion.hpp"
#include "fundamental/entities/robot.hpp"


void StrengthPotion::use(class Robot& owner){
    owner.addStatus(std::make_unique<Strength>(duration, power));
}