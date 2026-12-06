#include <cstdlib>
#include <stdexcept>
#include "factory.hpp"
#include "fundamental/world/world.hpp"

#define INVALID_FREQUENCY "Incorrect factory operating frequency."

Factory::Factory(int level, bool is_enemy_atr, std::unique_ptr<FixedDoubleChassis> chassis, int creation_frequency): 
Entity(level, is_enemy_atr, std::move(chassis)){
    if (creation_frequency <= 0) throw std::invalid_argument(INVALID_FREQUENCY);
    this->creation_frequency_ = creation_frequency;
    Shuffle(order_array_);
    CalculateCharacteristics();
    Heal(max_health_);
}

void Factory::Shuffle(std::array<int, 8>& array){
    for (int i = array.size()-1 ; i >= 0; i--){
        int j = rand() % (i+1);
        std::swap(array[i], array[j]);
    }
}

bool Factory::ObtainPermission(){
    if (step % creation_frequency_ == 0) {
        step = 1;
        return true;
    }
    step++;
    return false;
}

void Factory::ResetGen(){
    array_index_ = 1;
    Shuffle(order_array_);
}

void Factory::CalculateCharacteristics( ){
    max_health_ = 200 + 50*level_;
    view_radius_ = 1;
    revard_ = 300*level_;
    factory_robot_level_ = 1 + level_/4;
}

std::optional<Position_t> Factory::GetRelativePosition(){
    if (array_index_ >= spawn_offsets_.size()) {
        ResetGen();
        return std::nullopt;
    }
    return spawn_offsets_.at(order_array_.at(array_index_++));
}

std::vector<Position_t> Factory::GetBoundingCoords(){  
    return chassis_->getCoordVec();
}

void Factory::MarkDead() {
    type_ = FactoryType::dead;
}

std::unique_ptr<Factory> Factory::makeFactory(class World& world, int level, bool is_enemy_atr, int creation_frequency, Position_t left_bottom_coord){
    std::unique_ptr<FixedDoubleChassis> chassis = FixedDoubleChassis::makeFixedDoubleChassis(world, left_bottom_coord);  // проблема - умный казатель не имеет шасси
    if (!chassis) return nullptr;

    std::unique_ptr<Factory> factory = std::unique_ptr<Factory>(new Factory(level, is_enemy_atr, std::move(chassis), creation_frequency));
    world.GetField().Exploration(factory->IsEnemy(), factory->GetBoundingCoords(), factory->view_radius_);

    return factory;
}
