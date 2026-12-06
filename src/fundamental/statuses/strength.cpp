#include "fundamental/statuses/strength.hpp"
#include "fundamental/entities/robot.hpp"

void Strength::OnTurnStart(class Robot& owner){
    duration--;
    if (duration == 0) owner.DeleteStatus(StatusType::Strength);
}

StatusContainer Strength::GetStatusContainer(){
    return StatusContainer(GetType(), GetPower(), GetDuration());
}
