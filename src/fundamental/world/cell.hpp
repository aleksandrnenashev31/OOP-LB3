#ifndef CELL_HPP
#define CELL_HPP

#include "dictionaries/terrain_type.hpp"
#include <vector>
#include <memory>
#include <optional>
#include "fundamental/statuses/burning.hpp"
#include "fundamental/statuses/shield.hpp"
#include "fundamental/statuses/overload.hpp"
#include "fundamental/statuses/slowdown.hpp"
#include "fundamental/inventory/item.hpp"
#include "fundamental/inventory/energy_restoring_potion.hpp"
#include "fundamental/inventory/healing_potion.hpp"
#include "fundamental/inventory/strength_potion.hpp"
#include "render/item_container.hpp"

class Cell{ 
private:
    bool is_passable_atr_;
    int inaccessibility_;
    TerrainType terrain_;
    void DetermineTerrain();
    bool explored_by_ally_ = false;
    bool explored_by_enemy_ = false;

    int status_count = 0;
    std::vector<std::unique_ptr<Status>> cell_statuses;
    void AddRandomStatus();

    std::unique_ptr<Item> item_;
public:
    Cell(bool generate_random = true);
    bool IsPassable() const {return is_passable_atr_;};
    void SetPassable(bool is_passible);
    int GetInaccessibility() const {return inaccessibility_;}; 
    void AddInaccessibility(int value);
    void SetInaccessibility(int value) {inaccessibility_ = value; DetermineTerrain();};
    TerrainType GetTerrainType() const;
    void AllyExplore() {explored_by_ally_ = true;};
    void EnemyExplore() {explored_by_enemy_ = true;};
    bool IsExploredByEnemy() const {return (explored_by_enemy_);};
    bool IsExploredByAlly() const {return (explored_by_ally_);};
    std::vector<std::unique_ptr<Status>>& GetCellStatuses() {return cell_statuses;};
    void addStatus(std::unique_ptr<Status> status);
    std::optional<std::unique_ptr<Status>> revokeSingleStatus();
    std::unique_ptr<Item> revokeItem() {return std::move(item_);};
    const Item* GetItem() const { return item_.get(); }
    void SetItem(std::unique_ptr<Item> item) {item_ = std::move(item);};

    void AddRandomItem();
    std::optional<ItemContainer> GetItemContainer() const;
};
    

#endif