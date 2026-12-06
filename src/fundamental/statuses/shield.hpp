#ifndef SHIELD_HPP
#define SHIELD_HPP

#include "status.hpp"

class Shield : public Status{
private:
    int power;

    StatusType type = StatusType::Shield;

public:
    Shield(int power);
    Shield() : power(100){};
    int GetPower() const {return power;};

    virtual void OnDamageTaken(class Robot& owner, int& incomingDamage);
    virtual void OnTurnStart(class Robot& owner) override;
    virtual StatusType GetType() const override {return type;};
    virtual void StackStatus(const Status& other) override;
    virtual StatusContainer GetStatusContainer() override;
};


#endif