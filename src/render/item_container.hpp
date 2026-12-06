#ifndef ITEM_CONTAINER_HPP
#define ITEM_CONTAINER_HPP

#include "fundamental/inventory/item_types.hpp"
#include <optional>

class ItemContainer{
private:
    ItemTypes type;
public:
    ItemContainer(ItemTypes type) : type(type){};
    ItemTypes GetType() {return type;};
};

#endif