#include "slowdown.hpp"
#include "fundamental/entities/robot.hpp"

Slowdown::Slowdown(int duration) : duration(duration){}

void Slowdown::OnTurnStart(class Robot& owner){
    duration--;
    if (duration == 0) owner.DeleteStatus(StatusType::Slowdown);
}

void Slowdown::StackStatus(const Status& other) {
    if (other.GetType() == StatusType::Slowdown){
        const Slowdown& other_burning = static_cast<const Slowdown&>(other);
        duration += other_burning.duration;
    }
}

StatusContainer Slowdown::GetStatusContainer(){
    StatusContainer result = StatusContainer(GetType(), 0, GetDuration());
    result.ResetPower();
    return result;
}


