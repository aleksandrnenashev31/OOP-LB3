#include "shield.hpp"
#include "fundamental/entities/robot.hpp"

Shield::Shield(int power) : power(power){}

void Shield::OnDamageTaken(class Robot& owner, int& incomingDamage) {
    int damage_remainder = incomingDamage-power;
    if (damage_remainder <= 0) {
        incomingDamage = 0;
        power = -damage_remainder;
    } else {
        incomingDamage = damage_remainder;
        power = 0;
        owner.DeleteStatus(StatusType::Shield);
    }
}

void Shield::OnTurnStart(class Robot& owner) {
    if (power == 0) owner.DeleteStatus(StatusType::Shield);
}

void Shield::StackStatus(const Status& other) {
    if (other.GetType() == StatusType::Shield){
        const Shield& other_burning = static_cast<const Shield&>(other);
        power += other_burning.power;
    }
}

StatusContainer Shield::GetStatusContainer(){
    return StatusContainer(GetType(), GetPower());
}


