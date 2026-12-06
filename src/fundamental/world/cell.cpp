#include <cstdlib>
#include "fundamental/world/cell.hpp"
#include "fundamental/entities/robot.hpp"

Cell::Cell(bool generate_random){
    if (generate_random){
        is_passable_atr_ = rand() % 20 == 0 ? false : true; 
        inaccessibility_ = (rand() % 26) + (rand() % 26) + (rand() % 26) + (rand() % 26);
        AddRandomStatus();
        AddRandomStatus();
        AddRandomItem();

    } else{
        is_passable_atr_ = true;
        inaccessibility_ = 50;
        explored_by_ally_ = false;
        explored_by_enemy_ = false;
        status_count = 0;
    }
    DetermineTerrain();

}

void Cell::DetermineTerrain(){
    if (is_passable_atr_ == false){
        terrain_ = TerrainType::wall;
        return;
    }
    if (inaccessibility_ >= 85) {
        terrain_ = TerrainType::mire;
        return;
    }
    if (inaccessibility_ >= 70) {
        terrain_ = TerrainType::grass;
        return;
    }
    if (inaccessibility_ >= 40) {
        terrain_ = TerrainType::trail;
        return;
    }
    terrain_ = TerrainType::asphalt; 
}

TerrainType Cell::GetTerrainType() const {
    return terrain_;
}

void Cell::SetPassable(bool IsPassable) {
    is_passable_atr_ = IsPassable;
    DetermineTerrain();
};

void Cell::AddRandomStatus(){
    status_count++;
    int dice = 1 + (rand() % (40*status_count));
    switch (dice) {
    case 1:
        cell_statuses.push_back(std::make_unique<Burning>());
        break;
    case 2:
        cell_statuses.push_back(std::make_unique<Overload>());
        break;
    case 3:
        cell_statuses.push_back(std::make_unique<Shield>());
        break;
    case 4:
        cell_statuses.push_back(std::make_unique<Slowdown>());
        break;
    default:
        break;
    }
}

void Cell::addStatus(std::unique_ptr<Status> status){
    cell_statuses.push_back(std::move(status));
}


std::optional<std::unique_ptr<Status>> Cell::revokeSingleStatus(){
    if (cell_statuses.empty()) return std::nullopt;
    std::unique_ptr<Status> status = std::move(cell_statuses.back());
    cell_statuses.pop_back();
    return status;
}

void Cell::AddRandomItem(){
    if (item_.get()) return;
    int dice = 1 + (rand() % (30*status_count));
    switch (dice) {
    case 1:
        item_.reset(new HealingPotion());
        break;
    case 2:
        item_.reset(new StrengthPotion());
        break;
    case 3:
        item_.reset(new EnergyRestoringPotion());
        break;
    default:
        break;
    }
}

std::optional<ItemContainer> Cell::GetItemContainer() const {
    if (!item_.get()) return std::nullopt;
    return ItemContainer(item_->GetType());
}

void Cell::AddInaccessibility(int value){
    inaccessibility_ += value;
    DetermineTerrain();
}