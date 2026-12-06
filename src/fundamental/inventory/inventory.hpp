#ifndef INVENTORY_HPP
#define INVENTORY_HPP

#include <vector>
#include "fundamental/inventory/item.hpp"
#include <memory>

class Inventory{
private:
    std::vector<std::unique_ptr<Item>> items;

    std::unique_ptr<Item>* FindItem(ItemTypes type);
public:
    Inventory() {};
    void addItem(std::unique_ptr<Item> item);
    void useItem(class Robot& owner, ItemTypes type);
    const std::vector<std::unique_ptr<Item>>& GetItems() const {return items;};
    void deleteItem(ItemTypes type);
    void deleteItem(std::unique_ptr<Item>* item_in_inventory);
    std::vector<std::unique_ptr<Item>>& GetItems(){return items;};
};

#endif