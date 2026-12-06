#ifndef SLOWDOWN_HPP
#define SLOWDOWN_HPP

#include "status.hpp"

class Slowdown : public Status{
private:
    int duration;

    StatusType type = StatusType::Slowdown;

public:
    Slowdown(int duration);
    Slowdown() : duration(3){};
    int GetDuration() const {return duration;};
    
    virtual void OnTurnStart(class Robot& owner) override;
    virtual StatusType GetType() const override {return type;};
    virtual void StackStatus(const Status& other) override;
    virtual StatusContainer GetStatusContainer() override;
};


#endif