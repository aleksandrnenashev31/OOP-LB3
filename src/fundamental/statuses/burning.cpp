#include "burning.hpp"
#include "fundamental/entities/robot.hpp"

Burning::Burning(int damage, int duration) : damage(damage), duration(duration){}

void Burning::OnTurnStart(class Robot& owner){
    owner.TakeDamage(damage);
    duration--;
    if (duration == 0) owner.DeleteStatus(StatusType::Burning);
}

void Burning::StackStatus(const Status& other) {
    if (other.GetType() == StatusType::Burning){
        const Burning& other_burning = static_cast<const Burning&>(other);
        duration += other_burning.duration;
    }
}

StatusContainer Burning::GetStatusContainer(){
    return StatusContainer(GetType(), GetDamage(), GetDuration());
}


