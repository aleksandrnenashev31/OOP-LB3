#ifndef STATUS_HPP
#define STATUS_HPP

#include "status_types.hpp"
#include "render/status_container.hpp"

class Status {
public:
    virtual ~Status() = default;

    virtual void OnTurnStart(class Robot& owner) = 0;
    virtual StatusType GetType() const = 0;
    virtual void StackStatus(const Status& other) = 0;
    virtual StatusContainer GetStatusContainer() = 0;
};


#endif