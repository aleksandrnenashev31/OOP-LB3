#ifndef GAME_FIELD_HPP
#define GAME_FIELD_HPP

#include <vector>
#include "cell.hpp"
#include "position.hpp"

class GameField{
private:
    int x_axis_size_;
    int y_axis_size_;
    std::vector<std::vector<Cell>> cells_field_;
    void ValidateSize();
public:
    static constexpr int MIN_FIELD_SIZE = 0;
    static constexpr int MAX_FIELD_SIZE = 256;

    GameField(int x_axis_size, int y_axis_size, bool random_generate);
    bool InBounds(Position_t coords);
    Cell* GetCell(Position_t coords);
    void SetCell(Position_t pos, Cell&& cell);
    Position_t GetFieldCenter() {return {(x_axis_size_-MIN_FIELD_SIZE)/2, (y_axis_size_-MIN_FIELD_SIZE)/2};};
    void Exploration(bool robot_is_enemy, Position_t viewpoint, int view_radius);
    void Exploration(bool robot_is_enemy, std::vector<Position_t> viewpoints, int view_radius);
    std::vector<Position_t> InViewRadiusFilter(Position_t viewpoint, int radius, std::vector<Position_t> coords_to_check);
    bool InViewRadiusFilter(Position_t viewpoint, int radius, Position_t coords_to_check);
    bool WallIsExplored(bool is_enemy, Position_t coords);

    int GetWidth() {return x_axis_size_;};
    int GetHeight() {return y_axis_size_;};
};


#endif