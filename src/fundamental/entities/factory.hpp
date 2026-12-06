#ifndef FACTORY_HPP
#define FACTORY_HPP

#include <array>
#include <memory>
#include <optional>
#include "entity.hpp"
#include "position.hpp"
#include "dictionaries/factory_type.hpp"
#include "fundamental/chassis/fixed_double_chassis.hpp"

class Factory : public Entity{
private:
    FactoryType type_ = FactoryType::standard;
    int creation_frequency_;
    int step = 1;
    void CalculateCharacteristics() override;
    int factory_robot_level_;

    static constexpr std::array<Position_t, 8> spawn_offsets_ = {{
        { 0, -1}, { 1, -1}, 
        { 0,  2}, { 1,  2},
        {-1,  0}, {-1,  1},
        { 2,  0}, { 2,  1}, 
    }};
    std::array<int, 8> order_array_ = {0, 1, 2, 3, 4, 5, 6, 7};
    void Shuffle(std::array<int, 8>& array);
    int array_index_ = 0;

    Factory(int level, bool is_enemy_atr, std::unique_ptr<FixedDoubleChassis> chassis, int creation_frequency);  // можно сделать отдельный метод Entity::check_coord и entity::explor
public:
    static std::unique_ptr<Factory> makeFactory(class World& world, int level, bool is_enemy_atr, int creation_frequency, Position_t left_bottom_coord);

    bool ObtainPermission();
    void ResetGen();
    void MarkDead() override;
    std::optional<Position_t> GetRelativePosition();
    std::vector<Position_t> GetBoundingCoords() override;

    FactoryType GetType() {return type_;};
    int GetFactoryRobotLevel(){return factory_robot_level_;};  // фабрика должна сама спавнить роботов

    int GetCreationFrequency() {return creation_frequency_;};
    int GetStep() {return step;};
    int GetArrayIndex() {return array_index_;};
    std::array<int, 8> GetOrderArray() {return order_array_;};

    void SetStep(int step) {step = step;};
    void SetArrayIndex(int index) {array_index_ = index;};
    void SetOrderArray(std::array<int,8> array) {order_array_ = array;};
};

#endif