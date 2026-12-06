#ifndef STRENGTH_HPP
#define STRENGTH_HPP

#include "status.hpp"

class Strength : public Status{
private:
    int duration;
    int power;
    StatusType type = StatusType::Strength;

public:
    Strength(int duration, int power) : duration(duration) {};
    Strength() : duration(3), power(20){};
    int GetPower() const {return power;};
    int GetDuration() const {return duration;};
    
    virtual void OnTurnStart(class Robot& owner) override;
    virtual StatusType GetType() const override {return type;};
    virtual void StackStatus(const Status& other) override {};
    virtual StatusContainer GetStatusContainer() override;
};

#endif
