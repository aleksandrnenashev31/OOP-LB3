#ifndef BURNING_HPP
#define BURNING_HPP

#include "status.hpp"

class Burning : public Status{
private:
    int damage;
    int duration;

    StatusType type = StatusType::Burning;

public:
    Burning(int damage, int duration);
    Burning() : damage(30), duration(3){};
    
    int GetDamage() const {return damage;};
    int GetDuration() const {return duration;};

    virtual void OnTurnStart(class Robot& owner) override;
    virtual StatusType GetType() const override {return type;};
    virtual void StackStatus(const Status& other) override;
    virtual StatusContainer GetStatusContainer() override;
};


#endif