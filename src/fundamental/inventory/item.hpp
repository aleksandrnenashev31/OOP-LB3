#ifndef ITEM_HPP
#define ITEM_HPP

#include "fundamental/inventory/item_types.hpp"

class Item{
public:
    virtual void use(class Robot& owner) = 0;
    virtual ItemTypes GetType() const = 0;

    virtual ~Item() = default;
};

#endif