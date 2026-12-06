#include "fundamental/inventory/inventory.hpp"
#include "fundamental/entities/robot.hpp"

void Inventory::addItem(std::unique_ptr<Item> item){
    if (!item.get()) return;
    items.push_back(std::move(item));
}

std::unique_ptr<Item>* Inventory::FindItem(ItemTypes type){
    for (auto& item_ptr : items){
        if (item_ptr.get()->GetType() == type) return &item_ptr;
    }
    return nullptr;
}

void Inventory::deleteItem(ItemTypes type){
    std::unique_ptr<Item>* ptr = FindItem(type);
    if (!ptr) return;
    items.erase(items.begin() + (ptr - items.data()));
}

void Inventory::deleteItem(std::unique_ptr<Item>* item_in_inventory){
    if (!item_in_inventory) return;
    items.erase(items.begin() + (item_in_inventory - items.data()));
}

void Inventory::useItem(class Robot& owner, ItemTypes type){
    std::unique_ptr<Item>* item = FindItem(type);
    if (!item) return;
    item->get()->use(owner);
    deleteItem(item);
}