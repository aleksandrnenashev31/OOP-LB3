#include "overload.hpp"
#include "fundamental/entities/robot.hpp"

Overload::Overload(){}

void Overload::StackStatus(const Status& other) {}

StatusContainer Overload::GetStatusContainer(){
    return StatusContainer(GetType());
}


