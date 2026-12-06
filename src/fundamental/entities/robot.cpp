#include <algorithm>
#include <math.h>
#include "fundamental/entities/robot.hpp"
#include "fundamental/world/world.hpp"

Robot::Robot(int id, int level, bool is_enemy_atr, std::unique_ptr<MobileSingleChassis> chassis, bool is_playable_atr,  bool randomize_abilities = true) : 
Entity(level, is_enemy_atr, std::move(chassis)), id(id),
randomize_abilities_(randomize_abilities) {
    this->is_playable_atr_ = is_playable_atr;
    CalculateCharacteristics();
    Heal(max_health_);
    ResetEnergy();
    ResetStamina();
    DeterminedType();

    if (IsPlayable() && IsAlly()) inventory_.reset(new Inventory());
}

void Robot::CalculateCharacteristics(){
    max_health_ = 100 + 10*level_;
    view_radius_ = 5;
    attack_ = 20 + 2*level_;
    max_energy_ = 100 + 10*level_;
    exp_to_advance_level_ = 100 + 40*level_;
    max_stamina_ = 100 + 5*level_;
    attack_cost_ = 60;
    revard_ = level_*20;

    if (IsEnemy() && randomize_abilities_) { 
        switch (rand() % 2) {
        case 0:
            MakeAbility(AbilityTypes::TELEPORT, 1);
            break;
        
        default:
            MakeAbility(AbilityTypes::HEAL, 1);
        }
    }
}



void Robot::DeterminedType(){
    if (!IsPlayable()) type_ = RobotType::defective;
    else type_ = RobotType::standard;
}

void Robot::AddEnergy(int value){
    SetCurEnergy(std::clamp(cur_energy_ + value, 0, max_energy_));
}

void Robot::SpendEnergy(int value){
    SetCurEnergy(std::clamp(cur_energy_ - value, 0, max_energy_));
}

void Robot::try_upgrade(ILogger& logger){
    if (cur_exp_ > exp_to_advance_level_) {
        cur_exp_ -= exp_to_advance_level_;
        level_++;
        CalculateCharacteristics();
        logger.LogGameInfo("Робот (ID: " + std::to_string(id) + ") повысил уровень до " + std::to_string(level_) + ".");
    }
}

void Robot::MarkDead(){
    this->type_ = RobotType::dead;
}

void Robot::GainExperience(int value, ILogger& logger){
    cur_exp_ += value;
    while (cur_exp_ >= exp_to_advance_level_) try_upgrade(logger);
}

void Robot::Interaction(Entity& other_entity, ILogger& logger){
    int interaction_power = std::min(attack_, cur_stamina_*attack_/attack_cost_);
    if (IsEnemy() ^ other_entity.IsEnemy()){
        bool tmp = !other_entity.HasNoHealth();

        std::unique_ptr<Status>* strength_s = FindStatus(StatusType::Strength);
        int additional_damage = 0;
        if (strength_s) additional_damage += static_cast<Strength*>(strength_s->get())->GetPower();

        other_entity.TakeDamage(interaction_power+additional_damage);

        logger.LogGameInfo("Робот (ID: " + std::to_string(id) + ") атаковал врага. Нанесен урон: " + std::to_string(interaction_power + additional_damage) + ".");

        if (other_entity.HasNoHealth() && tmp) GainExperience(other_entity.GetRevard(), logger);
    } else {
        other_entity.Heal(interaction_power);
        logger.LogGameInfo("Робот (ID: " + std::to_string(id) + ") вылечил союзника на " + std::to_string(interaction_power) + " HP.");
    }
    this->SpendStamina(attack_cost_);
}


void Robot::SpendStamina(int value){
    cur_stamina_ = std::max(cur_stamina_-value, 0);
}

void Robot::SetStamina(int value){
    cur_stamina_ = std::clamp(value, 0, max_stamina_);
}

std::unique_ptr<Robot> Robot::makeRobot(class World& world, int level, bool is_enemy_atr, bool is_playable, Position_t robot_coord){
    std::unique_ptr<MobileSingleChassis> chassis = MobileSingleChassis::makeMobileSingleChassis(world, robot_coord);
    if (!chassis) return nullptr;

    std::optional<int> id = world.GetRegistry().GetUniqueID();
    if (id == std::nullopt) return nullptr;

    std::unique_ptr<Robot> robot = std::unique_ptr<Robot>(new Robot(id.value(), level, is_enemy_atr, std::move(chassis), is_playable, true));
    world.GetField().Exploration(robot->IsEnemy(), robot_coord, robot->view_radius_);

    return robot;
}

std::unique_ptr<Robot> Robot::makeRobotNoRandom(int unique_id, World& world, int level,
                                                bool is_enemy_atr, bool is_playable,
                                                Position_t robot_coord) {
    auto chassis = MobileSingleChassis::makeMobileSingleChassis(world, robot_coord);
    if (!chassis) return nullptr;
    return std::unique_ptr<Robot>(new Robot(unique_id, level, is_enemy_atr,
                                            std::move(chassis), is_playable, false));
}


void Robot::move(class fieldAndMovementInterface& world, Position_t coord, ILogger& logger){
    MobileSingleChassis* mobileChassis = static_cast<MobileSingleChassis*>(chassis_.get()); 
    MovementResult result = mobileChassis->move(world, coord);
    if (result == MovementResult::MOVED) {
        SpendStamina(world.GetField().GetCell(coord)->GetInaccessibility());
        Cell* cell = world.GetField().GetCell(coord);
        if (cell){
            std::optional<std::unique_ptr<Status>> status = cell->revokeSingleStatus();
            if (status){
                addStatus(std::move(status.value()));
            }
        }

        pickUpItem(world);
        logger.LogGameInfo("Робот (ID: " + std::to_string(id) + ") переместился на координаты (" + std::to_string(coord.x) + ", " + std::to_string(coord.y) + ").");
    }
    else if (result == MovementResult::ENTITY) {
        Entity* other_entity = world.getEntityAtCoord(coord);
        if (other_entity) Interaction(*other_entity, logger);
    } 
    else if (result == MovementResult::STOPPED) {
        logger.LogGameError("Ошибка перемещения: клетка (" + std::to_string(coord.x) + ", " + std::to_string(coord.y) + ") непроходима или находится за границей поля.");
    }
    
    world.GetField().Exploration(IsEnemy(), mobileChassis->getCoord(), view_radius_);
}

void Robot::moveUp(class fieldAndMovementInterface& world, ILogger& logger){
    move(world, GetCoords()+Position_t{0, 1}, logger);
}

void Robot::moveDown(class fieldAndMovementInterface& world, ILogger& logger){
    move(world, GetCoords()+Position_t{0, -1}, logger);
}

void Robot::moveRight(class fieldAndMovementInterface& world, ILogger& logger){
    move(world, GetCoords()+Position_t{1, 0}, logger);
}

void Robot::moveLeft(class fieldAndMovementInterface& world, ILogger& logger){
    move(world, GetCoords()+Position_t{-1, 0}, logger);
}



Ability* Robot::FindAbility(AbilityTypes type){
    for (auto& ab : abilities_){
        if (ab.get()->GetType() == type) return ab.get();
    }
    return nullptr;
}

Ability* Robot::GetAbilityToCast(AbilityTypes type, ILogger& logger){
    Ability* ability = FindAbility(type);

    if (!ability) {
        logger.LogGameError("Ошибка: у робота (ID: " + std::to_string(id) + ") нет способности данного типа.");
        return nullptr;
    }

    if (!CanCast()){
        SpendEnergy(ability->GetAbilityCost());
        logger.LogGameError("Ошибка: робот (ID: " + std::to_string(id) + ") не может применить способность (статус Перегрузка).");
        return nullptr;
    }

    if (cur_energy_ < ability->GetAbilityCost()) {
        logger.LogGameError("Ошибка: робот (ID: " + std::to_string(id) + ") не имеет достаточно энергии для способности.");
        return nullptr;
    }
    return ability;
}

void Robot::AddAbility(AbilityTypes type, int level){
    if (FindAbility(AbilityTypes::AREA_STRIKE)) return;
    MakeAbility(type, level);
}

void Robot::MakeAbility(AbilityTypes type, int level){
    switch (type) {
        case AbilityTypes::AREA_STRIKE:
            abilities_.push_back(std::make_unique<AreaStrike>(level));
            break;
        case AbilityTypes::RANGED_STRIKE:
            abilities_.push_back(std::make_unique<RangedStrike>(level));
            break;
        case AbilityTypes::TELEPORT:
            abilities_.push_back(std::make_unique<Teleport>(level));
            break;
        default:
            abilities_.push_back(std::make_unique<HealAbility>(level));
            break;
    }
}

void Robot::UpgradeAbility(AbilityTypes type){
    int total_level_exp = 20*level_*level_+80*level_;
    int tmp_exp = (total_level_exp + cur_exp_) - upgrade_ability_cost;
    if (tmp_exp < 0) return;

    Ability* ability = FindAbility(type);
    if (!ability) {
        MakeAbility(type, 1);
        RecalcUpdateAbilityCost();
        return;
    }
    ability->update();

    tmp_exp = cur_exp_;
    while (tmp_exp < upgrade_ability_cost) {
        level_--;
        CalculateCharacteristics();
        tmp_exp += exp_to_advance_level_;
    }
    cur_exp_ = tmp_exp - upgrade_ability_cost;

    RecalcUpdateAbilityCost();
}

void Robot::RecalcUpdateAbilityCost(){
    updates_num++;
    upgrade_ability_cost = pow(updates_num, 2.5) + 100*updates_num;
}

std::array<int, 4> Robot::getAbilityLevelsARHT(){
    std::array<int, 4> arr;
    int* ptr = arr.data();
    for (AbilityTypes ab : {AbilityTypes::AREA_STRIKE, AbilityTypes::RANGED_STRIKE, AbilityTypes::HEAL, AbilityTypes::TELEPORT}){
        Ability* ability = FindAbility(ab);
        if (!ability){
            *(ptr++) = 0;
            continue;
        }
        *(ptr++) = ability->getLevel();
    }
    return arr;
}

void Robot::addStatus(StatusType type){
    std::unique_ptr<Status>* status = FindStatus(type);
    if (!status) {
        statuses_.push_back(MakeDefaultStatus(type));
        return;
    }
    status->get()->StackStatus(*MakeDefaultStatus(type).get());
}

void Robot::addStatus(std::unique_ptr<Status> other_status){
    std::unique_ptr<Status>* status = FindStatus(other_status.get()->GetType());
    if (!status) {
        statuses_.push_back(std::move(other_status));
        return;
    }
    status->get()->StackStatus(*other_status.get());
}

std::unique_ptr<Status>* Robot::FindStatus(StatusType type){
    for (auto& s : statuses_){
        if (s.get()->GetType() == type) return &s;
    }
    return nullptr;
}

void Robot::DeleteStatus(StatusType type){
    std::unique_ptr<Status>* ptr = FindStatus(type);
    if (!ptr) return;
    statuses_.erase(statuses_.begin() + (ptr - statuses_.data()));
}

std::unique_ptr<Status> Robot::MakeDefaultStatus(StatusType type){
    std::unique_ptr<Status> status;
    switch (type) {
        case StatusType::Burning:
            status.reset(new Burning());
            break;
        case StatusType::Shield:
            status.reset(new Shield());
            break;
        case StatusType::Overload:
            status.reset(new Overload);
            break;
        case StatusType::Strength:
            status.reset(new Strength);
            break;
        case StatusType::Grasping:
            status.reset(new Grasping);
            break;
        default:
            status.reset(new Slowdown());
            break;
    }
    return std::move(status);
}

void Robot::OnTurnStart(){
    for (auto& s : statuses_) if (s.get()) s.get()->OnTurnStart(*this);
}

bool Robot::CanMove(){
    std::unique_ptr<Status>* s = FindStatus(StatusType::Slowdown);
    return (s == nullptr);
}

bool Robot::CanCast(){
    bool result = FindStatus(StatusType::Overload) == nullptr;
    DeleteStatus(StatusType::Overload);
    return (result);
}

void Robot::TakeDamage(int value){
    auto s = FindStatus(StatusType::Shield);
    if (s){
        Shield* shield = static_cast<Shield*>(s->get());
        shield->OnDamageTaken(*this, value);
    }
    Entity::TakeDamage(value);
}

void Robot::pickUpItem(class fieldAccessibleWorld& world){
    if (inventory_.get() && FindStatus(StatusType::Grasping)){
        inventory_.get()->addItem(world.GetField().GetCell(chassis_.get()->getCoord())->revokeItem());
    }
}

void Robot::UseItem(ItemTypes type, ILogger& logger){
    inventory_.get()->useItem(*this, type);
    logger.LogGameInfo("Робот (ID: " + std::to_string(id) + ") использовал предмет из инвентаря.");
}

void Robot::CopyAbilitiesFrom(const Robot& other) {
    abilities_.clear();

    for (const auto& ab : other.abilities_) {
        abilities_.push_back(ab->clone());
    }
    
    updates_num = other.updates_num;
    upgrade_ability_cost = other.upgrade_ability_cost;
}
