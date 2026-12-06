#include <stdexcept>
#include <cmath>
#include "game_field.hpp"

#define INCORRECT_FIELD_SIZE "Incorrect playing field size specified."

GameField::GameField(int x_axis_size, int y_axis_size, bool random_generate){
    this->x_axis_size_ = x_axis_size;
    this->y_axis_size_ = y_axis_size;
    ValidateSize();
    this->cells_field_.resize(y_axis_size_);
    for (int y = 0; y < y_axis_size_; y++){
        this->cells_field_[y].resize(x_axis_size_);
    }

    for (int i = 0; i < x_axis_size_; i++){
        for (int j = 0; j < y_axis_size_; j++){
            cells_field_[j][i] = Cell(random_generate);
        }
    }
    
}

void GameField::ValidateSize(){
    if (!Position_t{x_axis_size_, y_axis_size_}.InArea(Position_t{MIN_FIELD_SIZE, MIN_FIELD_SIZE}+1, {MAX_FIELD_SIZE, MAX_FIELD_SIZE})){
        throw std::invalid_argument(INCORRECT_FIELD_SIZE);
    }
}

bool GameField::InBounds(Position_t coords){
    if (!coords.InArea({MIN_FIELD_SIZE, MIN_FIELD_SIZE}, Position_t{x_axis_size_, y_axis_size_}-1)) return false;
    return true;
}

void GameField::Exploration(bool robot_is_enemy, Position_t viewpoint, int view_radius){
    for (int x = viewpoint.x-view_radius; x <= viewpoint.x+view_radius; x++){
        for (int y = viewpoint.y-view_radius; y <= viewpoint.y+view_radius; y++){
            if (!InBounds({x, y})) continue;
            if (!InViewRadiusFilter(viewpoint, view_radius, {x, y})) continue;
            Cell* cell = GetCell({x, y});
            if (robot_is_enemy) cell->EnemyExplore();
            else cell->AllyExplore();
        }
    }
}

void GameField::Exploration(bool robot_is_enemy, std::vector<Position_t> viewpoints, int view_radius){
    for (Position_t c : viewpoints){
        Exploration(robot_is_enemy, c, view_radius);
    }
}

std::vector<Position_t> GameField::InViewRadiusFilter(Position_t viewpoint, int radius, std::vector<Position_t> coords_to_check){
    std::vector<Position_t> result;
    for (Position_t& coords : coords_to_check){
        if (std::abs(coords.x-viewpoint.x) + std::abs(coords.y-viewpoint.y) <= radius){
            result.push_back(coords);
        }
    }
    return result;
}

bool GameField::InViewRadiusFilter(Position_t viewpoint, int radius, Position_t coords_to_check){
    if (std::abs(coords_to_check.x-viewpoint.x) + std::abs(coords_to_check.y-viewpoint.y) <= radius){
        return true;
    }
    return false;
}

bool GameField::WallIsExplored(bool is_enemy, Position_t coords){

    Cell* cell = GetCell(coords);
    if (cell->GetTerrainType() == TerrainType::wall){
        return (is_enemy ? cell->IsExploredByEnemy() : cell->IsExploredByAlly());
    }
    return false;
}

Cell* GameField::GetCell(Position_t coords){
    if (!coords.InArea(Position_t{MIN_FIELD_SIZE, MIN_FIELD_SIZE}, Position_t{x_axis_size_, y_axis_size_}-1)) return nullptr;
    return &cells_field_[coords.y][coords.x];
}

void GameField::SetCell(Position_t pos, Cell&& cell) {
    cells_field_.at(pos.y).at(pos.x) = std::move(cell);
}
