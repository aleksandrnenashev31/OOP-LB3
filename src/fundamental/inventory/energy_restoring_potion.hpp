#ifndef ENERGY_RESTORING_POTION_HPP
#define ENERGY_RESTORING_POTION_HPP

#include "fundamental/inventory/item.hpp"


class EnergyRestoringPotion : public Item{
private:
    int power = 50;

    ItemTypes type = ItemTypes::EnergyPotion;
public:
    virtual void use(class Robot& owner) override;
    virtual ItemTypes GetType() const override {return type;};
};

#endif