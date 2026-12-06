#ifndef HEALING_POTION_HPP
#define HEALING_POTION_HPP

#include "fundamental/inventory/item.hpp"

class HealingPotion : public Item {
private:
    int power = 30;

    ItemTypes type = ItemTypes::HealingPotion;
public: 
    HealingPotion(){};
    virtual void use(class Robot& owner) override;

    virtual ItemTypes GetType() const override {return type;};
};

#endif