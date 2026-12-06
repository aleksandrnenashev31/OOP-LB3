#ifndef ROBOT_HPP
#define ROBOT_HPP

#include "position.hpp"
#include "dictionaries/robot_type.hpp"
#include "dictionaries/faction_type.hpp"
#include "fundamental/chassis/mobile_single_chassis.hpp"
#include "fundamental/entities/entity.hpp"
#include "fundamental/world/interfaces/field_and_movement_interface.hpp"
#include <memory>
#include "fundamental/abilities/ability.hpp"
#include "fundamental/abilities/area_strike.hpp"
#include "fundamental/abilities/ranged_strike.hpp"
#include "fundamental/abilities/heal_ability.hpp"
#include "fundamental/abilities/teleport.hpp"
#include "fundamental/statuses/status.hpp"
#include "fundamental/statuses/status_types.hpp"
#include "fundamental/statuses/burning.hpp"
#include "fundamental/statuses/overload.hpp"
#include "fundamental/statuses/shield.hpp"
#include "fundamental/statuses/slowdown.hpp"
#include "fundamental/statuses/strength.hpp"
#include "fundamental/statuses/grasping.hpp"
#include "fundamental/inventory/inventory.hpp"
#include "logger/logger.hpp"

// договоренность: проверять шасси

class Robot : public Entity{
protected:
    void try_upgrade(ILogger& logger);
    bool is_playable_atr_;
    RobotType type_;
    
    void DeterminedType();
    
    int cur_energy_ = 0;
    int max_energy_;

    int attack_;
    int attack_cost_;
    
    int cur_exp_ = 0;
    int exp_to_advance_level_;
    
    int cur_stamina_ = 0;
    int max_stamina_;
    void CalculateCharacteristics() override;
    
    int updates_num = 0;
    std::vector<std::unique_ptr<Ability>> abilities_;
    void MakeAbility(AbilityTypes type, int level);
    int upgrade_ability_cost = 0;
    void RecalcUpdateAbilityCost();
    
    std::vector<std::unique_ptr<Status>> statuses_;
    std::unique_ptr<Status> MakeDefaultStatus(StatusType type);
    
    std::unique_ptr<Inventory> inventory_;
    void pickUpItem(class fieldAccessibleWorld& world);
    
    Robot(int id, int level, bool is_enemy_atr, std::unique_ptr<MobileSingleChassis> chassis, bool is_playable_atr, bool randomize_abilities);
    const int id; 
    bool randomize_abilities_ = true;
public:
    static std::unique_ptr<Robot> makeRobot(class World& world, int level, bool is_enemy_atr, bool is_playable, Position_t robot_coord);
    static std::unique_ptr<Robot> makeRobotNoRandom(int unique_id, World& world, int level,
    bool is_enemy_atr, bool is_playable,
    Position_t robot_coord);
    int GetCurEnergy() const {return cur_energy_;};
    int GetMaxEnergy() const {return max_energy_;};
    void AddEnergy(int value);
    void SpendEnergy(int value);
    void SetCurEnergy(int energy) {cur_energy_ = energy;};
    void ResetEnergy() {SetCurEnergy(max_energy_);};

    int GetID() const {return id;};
    
    int GetAttack() const {return attack_;};
    int GetAttackCost() const {return attack_cost_;};
    
    int GetCurExp() const {return cur_exp_;};
    int GetExpToAdvance() const {return exp_to_advance_level_;};
    void GainExperience(int value, ILogger& logger);
    void SetCurExp(int exp) {cur_exp_ = exp;};
    
    int GetCurStamina() const {return cur_stamina_;};
    int GetMaxStamina() const {return max_stamina_;};
    void SpendStamina(int value);
    void SetStamina(int value);
    void ResetStamina() {SetStamina(max_stamina_);};
    
    
    void Interaction(Entity& other_entity, ILogger& logger);
    bool IsPlayable() const {return is_playable_atr_;};
    void MarkDead() override;
    RobotType GetType() const {return type_;};
    
    void move(class fieldAndMovementInterface& world, Position_t coord, ILogger& logger);
    void moveUp(class fieldAndMovementInterface& world, ILogger& logger);
    void moveDown(class fieldAndMovementInterface& world, ILogger& logger);
    void moveRight(class fieldAndMovementInterface& world, ILogger& logger);
    void moveLeft(class fieldAndMovementInterface& world, ILogger& logger);
    
    
    Ability* FindAbility(AbilityTypes type);
    void AddAbility(AbilityTypes type, int level);
    Ability* GetAbilityToCast(AbilityTypes type, ILogger& logger);
    void UpgradeAbility(AbilityTypes type);
    int getUpgradeAbilityCost() const {return upgrade_ability_cost;};
    int GetUpdatesNum() const {return updates_num;};
    std::array<int, 4> getAbilityLevelsARHT();
    const std::vector<std::unique_ptr<Ability>>& GetAbilities() const { return abilities_; }

    const std::vector<std::unique_ptr<Status>>& GetStatuses() const { return statuses_; }
    void addStatus(StatusType type);
    void addStatus(std::unique_ptr<Status> other_status);
    std::unique_ptr<Status>* FindStatus(StatusType type);
    void DeleteStatus(StatusType type);

    const std::unique_ptr<Inventory>& GetInventory() const {return inventory_;};
    void UseItem(ItemTypes type, ILogger& logger);

    void OnTurnStart();
    bool CanMove();
    bool CanCast();
    virtual void TakeDamage(int value) override;

    void AddAbilityPtr(std::unique_ptr<Ability> ab) { abilities_.push_back(std::move(ab)); }
    void SetUpdatesNum(int n) { updates_num = n; }
    void SetUpgradeCost(int c) { upgrade_ability_cost = c; }

    void CopyAbilitiesFrom(const Robot& other);

    void ClearStatuses() { statuses_.clear(); }
};

#endif