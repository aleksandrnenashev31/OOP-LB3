#include "infrastructure/save_load_system.hpp"

nlohmann::json SaveLoadSystem::RobotToJson(const Robot& r){
    nlohmann::json j;

    j["id"]          = r.GetID();
    j["level"]       = r.GetLevel();
    j["faction"]     = static_cast<int>(r.GetFaction());
    j["type"]        = static_cast<int>(r.GetType());
    j["is_playable"] = r.IsPlayable();

    Position_t c = r.GetCoords();
    j["coords"] = { {"x", c.x}, {"y", c.y} };

    j["hp"] = { {"cur", r.GetCurHealth()}, {"max", r.GetMaxHealth()} };

    j["energy"] = { {"cur", r.GetCurEnergy()}, {"max", r.GetMaxEnergy()} };

    j["stamina"] = { {"cur", r.GetCurStamina()}, {"max", r.GetMaxStamina()} };

    j["attack"] = {
        {"value", r.GetAttack()},
        {"cost",  r.GetAttackCost()}
    };

    j["exp"] = {
        {"cur",        r.GetCurExp()},
        {"to_advance", r.GetExpToAdvance()}
    };
    j["view_radius"]       = r.GetViewRadius();
    j["reward"]            = r.GetRevard();
    j["updates_num"]       = r.GetUpdatesNum();
    j["upgrade_ability_cost"] = r.getUpgradeAbilityCost();

    j["abilities"] = nlohmann::json::array();
    for (const auto& ab : r.GetAbilities()) {
        j["abilities"].push_back(AbilityToJson(*ab));
    }


    j["statuses"] = nlohmann::json::array();
    for (const auto& st : r.GetStatuses()) {
        j["statuses"].push_back(StatusToJson(*st));
    }

    
    j["items"] = nlohmann::json::array();
    auto& inv = r.GetInventory();
    if (inv) {
        for (const auto& item : inv->GetItems()) {
            j["items"].push_back(ItemToJson(*item));
        }
    }

    return j;
}

nlohmann::json SaveLoadSystem::FactoryToJson(Factory& f) {
    nlohmann::json j;
    j["level"]   = f.GetLevel();
    j["faction"] = static_cast<int>(f.GetFaction());
    j["type"]    = static_cast<int>(f.GetType());
    j["hp"]      = { {"cur", f.GetCurHealth()}, {"max", f.GetMaxHealth()} };

    Position_t c = f.GetCoords();
    j["coords"]  = { {"x", c.x}, {"y", c.y} };

    j["creation_frequency"]   = f.GetCreationFrequency(); 
    j["step"]                 = f.GetStep(); 
    j["factory_robot_level"]  = f.GetFactoryRobotLevel();
    j["array_index"]          = f.GetArrayIndex(); 
    j["order_array"]          = f.GetOrderArray(); 
    return j;
}

nlohmann::json SaveLoadSystem::AbilityToJson(const Ability& ab){
    nlohmann::json j;

    j["type"] = static_cast<int>(ab.GetType());
    j["level"] = ab.getLevel();

    return j;
}

nlohmann::json SaveLoadSystem::StatusToJson(const Status& s) {
    nlohmann::json j;
    j["type"] = static_cast<int>(s.GetType());

    switch (s.GetType()) {
        case StatusType::Burning: {
            const auto& b = static_cast<const Burning&>(s);
            j["damage"]   = b.GetDamage();
            j["duration"] = b.GetDuration();
            break;
        }
        case StatusType::Shield: {
            const auto& sh = static_cast<const Shield&>(s);
            j["power"] = sh.GetPower();
            break;
        }
        case StatusType::Slowdown: {
            const auto& sl = static_cast<const Slowdown&>(s);
            j["duration"] = sl.GetDuration();
            break;
        }
        case StatusType::Strength: {
            const auto& st = static_cast<const Strength&>(s);
            j["duration"] = st.GetDuration();
            j["power"]    = st.GetPower();
            break;
        }
        case StatusType::Overload:
            break;
        case StatusType::Grasping:
            break;
    }
    return j;
}

nlohmann::json SaveLoadSystem::ItemToJson(const Item& it) {
    nlohmann::json j;
    j["type"] = static_cast<int>(it.GetType());
    return j;
}

nlohmann::json SaveLoadSystem::CellToJson(Cell& c, int x, int y) {
    nlohmann::json j;
    j["x"] = x;
    j["y"] = y;
    j["passable"]        = c.IsPassable();
    j["inaccessibility"] = c.GetInaccessibility();
    j["terrain"]         = static_cast<int>(c.GetTerrainType());
    j["explored_ally"]   = c.IsExploredByAlly();
    j["explored_enemy"]  = c.IsExploredByEnemy();

    j["statuses"] = nlohmann::json::array();
    for (const auto& s : c.GetCellStatuses())
        j["statuses"].push_back(StatusToJson(*s));

    if (const Item* it = c.GetItem()) j["item"] = ItemToJson(*it);
    return j;
}

nlohmann::json SaveLoadSystem::RegistryToJson(Registry& reg) {  // список занятых id загружать в load-методе, а не хранить
    nlohmann::json j;
    j["robots"] = nlohmann::json::array();
    for (Robot* r : reg.GetRobotsPtrList())
        j["robots"].push_back(RobotToJson(*r));

    j["factories"] = nlohmann::json::array();
    for (Factory* f : reg.GetFactoriesPtrList())
        j["factories"].push_back(FactoryToJson(*f));
    return j;
}

nlohmann::json SaveLoadSystem::WorldToJson(World& w) {
    nlohmann::json j;
    j["width"]  = w.GetField().GetWidth();
    j["height"] = w.GetField().GetHeight();

    j["registry"] = RegistryToJson(w.GetRegistry());

    j["field"] = nlohmann::json::object();
    j["field"]["cells"] = nlohmann::json::array();
    for (int y = 0; y < w.GetField().GetHeight(); ++y)
        for (int x = 0; x < w.GetField().GetWidth(); ++x)
            j["field"]["cells"].push_back(
                CellToJson(*w.GetField().GetCell({x, y}), x, y)); 

    return j;
}






std::unique_ptr<Ability> SaveLoadSystem::AbilityFromJson(const nlohmann::json& j) {
    if (!j.contains("type") || !j.contains("level")) return nullptr;
    auto type = static_cast<AbilityTypes>(j.at("type").get<int>());
    int level = j.at("level").get<int>();
    if (level < 1 || level > 15) return nullptr;
    switch (type) {
        case AbilityTypes::AREA_STRIKE:   return std::make_unique<AreaStrike>(level);
        case AbilityTypes::RANGED_STRIKE: return std::make_unique<RangedStrike>(level);
        case AbilityTypes::HEAL:          return std::make_unique<HealAbility>(level);
        case AbilityTypes::TELEPORT:      return std::make_unique<Teleport>(level);
    }
    return nullptr;
}

std::unique_ptr<Status> SaveLoadSystem::StatusFromJson(const nlohmann::json& j) {
    if (!j.contains("type")) return nullptr;
    auto type = static_cast<StatusType>(j.at("type").get<int>());
    switch (type) {
        case StatusType::Burning:
            if (!j.contains("damage") || !j.contains("duration")) return nullptr;
            return std::make_unique<Burning>(j.at("damage").get<int>(),
                                             j.at("duration").get<int>());
        case StatusType::Shield:
            if (!j.contains("power")) return nullptr;
            return std::make_unique<Shield>(j.at("power").get<int>());
        case StatusType::Slowdown:
            if (!j.contains("duration")) return nullptr;
            return std::make_unique<Slowdown>(j.at("duration").get<int>());
        case StatusType::Strength:
            if (!j.contains("duration") || !j.contains("power")) return nullptr;
            return std::make_unique<Strength>(j.at("duration").get<int>(),
                                              j.at("power").get<int>());
        case StatusType::Overload: return std::make_unique<Overload>();
        case StatusType::Grasping: return std::make_unique<Grasping>();
    }
    return nullptr;
}

std::unique_ptr<Item> SaveLoadSystem::ItemFromJson(const nlohmann::json& j) {
    if (!j.contains("type")) return nullptr;
    auto type = static_cast<ItemTypes>(j.at("type").get<int>());
    switch (type) {
        case ItemTypes::HealingPotion:  return std::make_unique<HealingPotion>();
        case ItemTypes::EnergyPotion:   return std::make_unique<EnergyRestoringPotion>();
        case ItemTypes::StrengthPotion: return std::make_unique<StrengthPotion>();
    }
    return nullptr;
}

std::optional<Cell> SaveLoadSystem::CellFromJson(const nlohmann::json& j) {
    if (!j.contains("passable") || !j.contains("inaccessibility")) return std::nullopt;
    bool passable = j.at("passable").get<bool>();
    int  inacc    = j.at("inaccessibility").get<int>();
    if (inacc < 0) return std::nullopt;

    Cell c = Cell(false);
    c.SetPassable(passable);
    c.SetInaccessibility(inacc);
    if (j.value("explored_ally", false))  c.AllyExplore();
    if (j.value("explored_enemy", false)) c.EnemyExplore();

    if (j.contains("statuses")) {
        if (!j["statuses"].is_array()) return std::nullopt;
        for (const auto& sj : j["statuses"]) {
            auto st = StatusFromJson(sj);
            if (!st) return std::nullopt;
            c.addStatus(std::move(st));
        }
    }
    if (j.contains("item")) {
        auto item = ItemFromJson(j["item"]);
        if (!item) return std::nullopt;
        c.SetItem(std::move(item));
    }
    return c;
}

std::unique_ptr<Robot> SaveLoadSystem::RobotFromJson(const nlohmann::json& j, World& world) {
    if (!j.contains("id") || !j.contains("coords") || !j.contains("level")
        || !j.contains("faction") || !j.contains("is_playable"))
        return nullptr;

    int id    = j.at("id").get<int>();
    int level = j.at("level").get<int>();
    if (id < 0 || level < 1) return nullptr;

    bool is_enemy = j.at("faction").get<int>() == static_cast<int>(FactionType::enemy);
    bool playable = j.at("is_playable").get<bool>();
    Position_t pos{ j["coords"].at("x").get<int>(), j["coords"].at("y").get<int>() };

    auto robot = Robot::makeRobotNoRandom(id, world, level, is_enemy, playable, pos);
    if (!robot) return nullptr;

    if (j.contains("hp")) {
        int cur = j["hp"].at("cur").get<int>();
        if (cur < 0 || cur > robot->GetMaxHealth()) return nullptr;
        robot->SetCurHealth(cur);
    }
    if (j.contains("energy")) {
        int cur = j["energy"].at("cur").get<int>();
        if (cur < 0 || cur > robot->GetMaxEnergy()) return nullptr;
        robot->SetCurEnergy(cur);
    }
    if (j.contains("stamina")) {
        int cur = j["stamina"].at("cur").get<int>();
        if (cur < 0 || cur > robot->GetMaxStamina()) return nullptr;
        robot->SetStamina(cur);
    }
    if (j.contains("exp")) {
        int cur = j["exp"].at("cur").get<int>();
        if (cur < 0) return nullptr;
        robot->SetCurExp(cur);
    }
    if (j.contains("updates_num"))
        robot->SetUpdatesNum(j.at("updates_num").get<int>());
    if (j.contains("upgrade_ability_cost"))
        robot->SetUpgradeCost(j.at("upgrade_ability_cost").get<int>());

    if (j.contains("view_radius"))
        robot->SetViewRadius(j.at("view_radius").get<int>());

    if (j.contains("abilities")) {
        if (!j["abilities"].is_array()) return nullptr;
        for (const auto& aj : j["abilities"]) {
            auto ab = AbilityFromJson(aj);
            if (!ab) return nullptr;
            robot->AddAbilityPtr(std::move(ab));
        }
    }

    if (j.contains("statuses")) {
        if (!j["statuses"].is_array()) return nullptr;
        for (const auto& sj : j["statuses"]) {
            auto st = StatusFromJson(sj);
            if (!st) return nullptr;
            robot->addStatus(std::move(st));
        }
    }

    if (auto& inv = robot->GetInventory()) {
        if (j.contains("items")) {
            if (!j["items"].is_array()) return nullptr;
            for (const auto& ij : j["items"]) {
                auto item = ItemFromJson(ij);
                if (!item) return nullptr;
                inv->addItem(std::move(item));
            }
        }
    }

    return robot;
}

std::unique_ptr<Factory> SaveLoadSystem::FactoryFromJson(const nlohmann::json& j, World& world) {
    if (!j.contains("coords") || !j.contains("creation_frequency")) return nullptr;
    int level = j.at("level").get<int>();
    bool is_enemy = j.at("faction").get<int>() == static_cast<int>(FactionType::enemy);
    int freq = j.at("creation_frequency").get<int>();
    if (freq <= 0) return nullptr;
    Position_t c{ j["coords"].at("x").get<int>(), j["coords"].at("y").get<int>() };

    auto f = Factory::makeFactory(world, level, is_enemy, freq, c);
    if (!f) return nullptr;

    if (j.contains("step"))         f->SetStep(j.at("step").get<int>());
    if (j.contains("array_index"))  f->SetArrayIndex(j.at("array_index").get<int>());
    if (j.contains("order_array"))  f->SetOrderArray(j.at("order_array").get<std::array<int,8>>());
    if (j.contains("hp"))           f->SetCurHealth(j["hp"].at("cur").get<int>());
    return f;
}

bool SaveLoadSystem::RegistryFromJson(const nlohmann::json& j, World& world) {
    if (!j.contains("robots") || !j["robots"].is_array()) return false;
    if (!j.contains("factories") || !j["factories"].is_array()) return false;

    auto& reg = world.GetRegistry();

    for (const auto& rj : j["robots"]) {
        auto robot = RobotFromJson(rj, world);
        if (!robot) return false;
        reg.PutEntity(std::move(robot));
    }

    for (const auto& fj : j["factories"]) {
        auto factory = FactoryFromJson(fj, world);
        if (!factory) return false;
        reg.PutEntity(std::move(factory));
    }
    return true;
}

std::optional<World> SaveLoadSystem::WorldFromJson(const nlohmann::json& j) {
    if (!j.contains("width") || !j.contains("height")) return std::nullopt;
    int w = j.at("width").get<int>();
    int h = j.at("height").get<int>();
    if (w < GameField::MIN_FIELD_SIZE || w > GameField::MAX_FIELD_SIZE
        || h < GameField::MIN_FIELD_SIZE || h > GameField::MAX_FIELD_SIZE)
        return std::nullopt;

    World world(w, h, false);

    if (!j.contains("field") || !j["field"].contains("cells")) return std::nullopt;
    const auto& cells = j["field"]["cells"];
    if (!cells.is_array() || cells.size() != static_cast<size_t>(w) * h) return std::nullopt;

    size_t i = 0;
    for (int y = 0; y < h; ++y)
        for (int x = 0; x < w; ++x) {
            auto cell = CellFromJson(cells[i++]);
            if (!cell) return std::nullopt;
            world.GetField().SetCell({x, y}, std::move(*cell));
        }

    if (!j.contains("registry")) return std::nullopt;
    if (!RegistryFromJson(j["registry"], world)) return std::nullopt;

    return world;
}

bool SaveLoadSystem::Save(World& w, int last_turn_robot_id, int current_level, LevelGeneratorsTypes type, const std::string& path, ILogger& logger) {
    try {
        logger.LogProgramInfo("Сохранение игры в файл: " + path);

        std::ofstream f(path);
        if (!f) {
            logger.LogProgramError("Ошибка сохранения: не удалось открыть файл " + path + " для записи.");
            return false;
        }
        auto j = WorldToJson(w);
        j["last_turn_robot_id"] = last_turn_robot_id;
        j["current_level"]      = current_level;
        j["generator_type"] = static_cast<int>(type);
        f << j.dump(2);
        return f.good();
    } catch (...) { 
        logger.LogProgramError("Ошибка сохранения: исключение при записи в файл " + path);
        return false; 
    }
}

std::optional<std::tuple<World, int, int, LevelGeneratorsTypes>> SaveLoadSystem::Load(const std::string& path, ILogger& logger) {
    logger.LogProgramInfo("Попытка загрузки игры из файла: " + path);
    
    std::ifstream f(path);
    if (!f) {
        logger.LogProgramError("Ошибка загрузки: файл " + path + " не найден или недоступен.");
        return std::nullopt;
    }
    nlohmann::json j;
    try { j = nlohmann::json::parse(f); }
    catch (...) { 
        logger.LogProgramError("Ошибка загрузки: файл " + path + " поврежден (некорректный JSON).");
        return std::nullopt; 
    }

    auto world = WorldFromJson(j);
    if (!world) {
        logger.LogProgramError("Ошибка загрузки: невалидные данные уровня в файле " + path);
        return std::nullopt;
    }
    
    int last_turn = j.value("last_turn_robot_id", -1);
    int level     = j.value("current_level", 0);
    LevelGeneratorsTypes type = static_cast<LevelGeneratorsTypes>(j.value("generator_type", 0));
    
    return std::make_tuple(std::move(*world), last_turn, level, type);
}

std::optional<LevelGeneratorsTypes> SaveLoadSystem::LoadGenType(const std::string& path, ILogger& logger) {
    logger.LogProgramInfo("Запрос типа генератора из файла: " + path);
    
    try {
        std::ifstream f(path);
        if (!f) {
            logger.LogProgramError("Ошибка чтения типа генератора: файл " + path + " не найден.");
            return std::nullopt;
        }
        nlohmann::json j;
        try { j = nlohmann::json::parse(f); }
        catch (...) { 
            logger.LogProgramError("Ошибка чтения типа генератора: файл " + path + " поврежден (некорректный JSON).");
            return std::nullopt; 
        }

        if (!Validate(j)) {
            logger.LogProgramError("Ошибка чтения типа генератора: невалидные данные в файле " + path);
            return std::nullopt;
        }

        if (!j.contains("generator_type") || !j["generator_type"].is_number_integer()) {
            logger.LogProgramError("Ошибка чтения типа генератора: отсутствует или некорректен параметр 'generator_type'.");
            return std::nullopt;
        }

        LevelGeneratorsTypes type = static_cast<LevelGeneratorsTypes>(j.value("generator_type", 0));
        
        return type;
    } catch (...) {
        return std::nullopt;
    }
}

bool SaveLoadSystem::Validate(const nlohmann::json& j) {
    if (!j.is_object()) return false;
    if (!j.contains("width") || !j.contains("height")) return false;
    if (!j.contains("last_turn_robot_id") || !j.contains("current_level") || !j.contains("generator_type")) return false;
    if (!j.contains("field") || !j.contains("registry")) return false;

    int gen = j["generator_type"].get<int>();
    if (gen < 0 || gen > 2) return false;
    if (j["current_level"].get<int>() < 0) return false;

    int w = j["width"].get<int>();
    int h = j["height"].get<int>();

    std::set<int> ids;
    std::set<std::pair<int, int>> busy;
    bool has_player = false;

    for (const auto& r : j["registry"]["robots"]) {
        int id = r.at("id").get<int>();
        int x = r.at("coords").at("x").get<int>();
        int y = r.at("coords").at("y").get<int>();

        if (x < 0 || x >= w || y < 0 || y >= h) return false;
        if (ids.count(id) || busy.count({x, y})) return false;

        ids.insert(id);
        busy.insert({x, y});
        if (r.at("is_playable").get<bool>()) has_player = true;
    }

    return has_player;
}

