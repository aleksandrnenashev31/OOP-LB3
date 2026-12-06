#ifndef OVERLOAD_HPP
#define OVERLOAD_HPP

#include "status.hpp"

class Overload : public Status{
private:
    StatusType type = StatusType::Overload;

public:
    Overload();
    
    virtual void OnTurnStart(class Robot& owner) override {};
    virtual StatusType GetType() const override {return type;};
    virtual void StackStatus(const Status& other) override;
    virtual StatusContainer GetStatusContainer() override;
};


#endif