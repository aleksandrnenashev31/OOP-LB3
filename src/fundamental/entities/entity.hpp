#ifndef ENTITY_HPP
#define ENTITY_HPP

#include <vector>
#include "dictionaries/faction_type.hpp"
#include "position.hpp"
#include "fundamental/chassis/chassis.hpp"
#include <memory>

class Entity{
protected:
    int level_;

    FactionType faction_;
    std::unique_ptr<Chassis> chassis_;

    int cur_health_ = 0;
    int max_health_;

    int view_radius_;
    int revard_;

    virtual void CalculateCharacteristics();
public:
    Entity(int level, bool is_enemy_atr, std::unique_ptr<Chassis> chassis);

    int GetCurHealth() const {return cur_health_;};
    int GetMaxHealth() const {return max_health_;};
    void SetCurHealth(int health);
    void Heal(int value);

    virtual void TakeDamage(int value);
    virtual void MarkDead() {};
    bool HasNoHealth() {return cur_health_ == 0;};

    void SetCoords(Position_t coords) {chassis_->setCoord(coords);};
    Position_t GetCoords() const {return chassis_->getCoord();};

    bool IsEnemy() {return faction_ == FactionType::enemy;};
    bool IsAlly() {return !IsEnemy();};
    
    int GetLevel() const {return level_;};
    void SetLevel(int level);

    int GetViewRadius() const {return view_radius_;};   
    void SetViewRadius(int radius) {view_radius_ = radius;}; 
    int GetRevard() const {return revard_;};

    FactionType GetFaction() const {return faction_;};
    virtual std::vector<Position_t> GetBoundingCoords();
};

#endif