#include "fundamental/inventory/energy_restoring_potion.hpp"
#include "fundamental/entities/robot.hpp"


void EnergyRestoringPotion::use(class Robot& owner){
    owner.AddEnergy(power);
}