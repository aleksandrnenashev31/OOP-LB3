#include "render/status_container.hpp"


std::string StatusContainer::StatusContToString(){
    std::optional<StatusType> type = GetType();
    if (!type) return "No";
    
    std::stringstream ss;
    switch (type.value()){
        case StatusType::Burning:
            ss << "Burning : " << GetPower().value() << " : " << GetDuration().value();
            break;
        case StatusType::Overload:
            ss << "Overload : " << "-" << " : " << "-";
            break;
        case StatusType::Shield:
            ss << "Shield : " << GetPower().value() << " : " << "-";
            break;
        case StatusType::Strength:
            ss << "Strength : " << GetPower().value() << " : " << GetDuration().value();
            break;
        case StatusType::Grasping:
            ss << "Grasping : picking up objects!";
            break;
        
        default:
            ss << "Slowdown : " << "-" << " : " << GetDuration().value();
            break;
        }

    return ss.str();
}