#ifndef SAVE_LOAD_SYSTEM_HPP
#define SAVE_LOAD_SYSTEM_HPP

#include <nlohmann/json.hpp>
#include "fundamental/entities/robot.hpp"
#include "fundamental/world/world.hpp"
#include "dictionaries/level_generators_types.hpp"
#include "logger/logger.hpp"
#include <fstream>
#include <tuple>
#include <set>

class SaveLoadSystem {
private:
    bool Validate(const nlohmann::json& j);
public:
    nlohmann::json RobotToJson(const Robot& robot);
    nlohmann::json FactoryToJson(Factory& factory);
    

    nlohmann::json AbilityToJson(const Ability& ab);
    nlohmann::json StatusToJson(const Status& s);
    nlohmann::json ItemToJson(const Item& item);

    nlohmann::json CellToJson(Cell& c, int x, int y);
    nlohmann::json RegistryToJson(Registry& robot);

    nlohmann::json WorldToJson(World& robot);


    std::unique_ptr<Ability> AbilityFromJson(const nlohmann::json& j);
    std::unique_ptr<Status>  StatusFromJson(const nlohmann::json& j);
    std::unique_ptr<Item>    ItemFromJson(const nlohmann::json& j);

    std::optional<Cell> CellFromJson(const nlohmann::json& j);
    std::unique_ptr<Robot> RobotFromJson(const nlohmann::json& j, World& world);
    std::unique_ptr<Factory> FactoryFromJson(const nlohmann::json& j, World& world);

    bool RegistryFromJson(const nlohmann::json& j, World& world);
    std::optional<World> WorldFromJson(const nlohmann::json& j);

    bool Save(World& w, int last_turn_robot_id, int current_level, LevelGeneratorsTypes type, const std::string& path, ILogger& logger);
    std::optional<std::tuple<World, int, int, LevelGeneratorsTypes>> Load(const std::string& path, ILogger& logger);
    std::optional<LevelGeneratorsTypes> LoadGenType(const std::string& path, ILogger& logger);
};

#endif