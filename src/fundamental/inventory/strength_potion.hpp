#ifndef STRENGTH_POTION_HPP
#define STRENGTH_POTION_HPP

#include "fundamental/inventory/item.hpp"

class StrengthPotion : public Item {
private:
    int power = 20;
    int duration = 2;

    ItemTypes type = ItemTypes::StrengthPotion;
public: 
    virtual void use(class Robot& owner) override;

    virtual ItemTypes GetType() const override {return type;};
};

#endif