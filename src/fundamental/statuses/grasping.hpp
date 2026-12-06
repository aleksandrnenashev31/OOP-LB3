#ifndef GRASPING_HPP
#define GRASPING_HPP

#include "fundamental/statuses/status.hpp"

class Grasping : public Status{
private:
    StatusType type = StatusType::Grasping;

public:
    Grasping() {};
    
    virtual void OnTurnStart(class Robot& owner) override {};
    virtual StatusType GetType() const override {return type;};
    virtual void StackStatus(const Status& other) override {};
    virtual StatusContainer GetStatusContainer() override {return StatusContainer(type);};
};

#endif