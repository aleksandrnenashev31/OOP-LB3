#include "turn_manager/turn_manager.hpp"

TurnManager::TurnManager(GameLevel& level, SnapshotConfig& cfg, Renderer& render, Player& player, Ai& ai, InputSystem& input, ILogger& logger) :
level_(level), cfg_(cfg), render_(render), player_(player), ai_(ai), input_(input), world_(level.GetWorld()), logger_(logger) { 
// договоренность - проверяйте корректность GameLevel перед инициализацией обработчика ходов
    active_robot_ = world_.GetRegistry().GetFirstPlayableRobot();
    MakeQueue();
}

bool TurnManager::turnOrderCmpr(const Robot *first, const Robot *second){
    if (first->GetMaxStamina() == second->GetMaxStamina())
        return first->GetID() < second->GetID();
    return first->GetMaxStamina() > second->GetMaxStamina();
}

void TurnManager::MakeQueue(){
    std::vector<Robot*> list = world_.GetRegistry().GetRobotsPtrList();
    std::sort(list.begin(), list.end(), turnOrderCmpr);
    this->robots_queue_ = list;

    factory_queue_ = world_.GetRegistry().GetFactoriesPtrList();
}

Robot* TurnManager::GetFirstAllyOrSomebody(){
    if (robots_queue_.empty()) return nullptr;
    Robot* result = robots_queue_.at(0);
    for (auto it = robots_queue_.rbegin(); it != robots_queue_.rend(); it++){
        if ((*it)->IsAlly()) result = *it;
    }
    return result;
}

Robot* TurnManager::GetFirstPlayable(){
    if (robots_queue_.empty()) return nullptr;
    Robot* result = nullptr;
    for (auto& robot : robots_queue_){
        if (robot->IsPlayable()) result = robot;
    }
    if (!result) result = GetFirstAllyOrSomebody();
    return result;
}

TurnResult TurnManager::Run(){ 
    MakeQueue();
    active_robot_ = GetFirstAllyOrSomebody();  // а мы можем получить камеру не игрока, даже если игрок есть?
    if (!active_robot_) return TurnResult::Exception;
    render_position_ = active_robot_->GetCoords();
    RefreshScreen();

    while (world_.GetRegistry().ContainEnemies() && world_.GetRegistry().ContainAllies()){
        logger_.LogGameInfo("Начало нового раунда.");
        active_robot_ = GetFirstPlayable();
        if (!active_robot_) return TurnResult::Exception;
        for (auto& robot : robots_queue_){
            if (level_.GetLastMovedRobotId() != -1 && robot->GetID() != level_.GetLastMovedRobotId()) continue;
            level_.SetLastMovedRobotId(-1);
            
            RobotTurnResult res = RunTurn(*robot);
            if (res == RobotTurnResult::Pause) {
                level_.SetLastMovedRobotId(robot->GetID());
                logger_.LogGameInfo("Игра приостановлена во время хода робота ID: " + std::to_string(robot->GetID()));
                return TurnResult::Pause;
            }
            if (res == RobotTurnResult::Load) {
                logger_.LogProgramInfo("Запрошена загрузка во время хода робота ID: " + std::to_string(robot->GetID()));
                level_.SetLastMovedRobotId(robot->GetID());
                return TurnResult::Load;
            }
            if (res == RobotTurnResult::Save) {logger_.LogProgramInfo("Запрошено сохранение во время хода робота ID: " + std::to_string(robot->GetID()));
                level_.SetLastMovedRobotId(robot->GetID());
                return TurnResult::Save;
            }
        }
        for (auto& factory : factory_queue_){
            if (factory->HasNoHealth()) break;
            logger_.LogGameInfo("Действие фабрики. Фабрика пытается создать робота.");
            world_.FactoryAction(*factory, false);
        }
        
        world_.AtEndOfRound();
        MakeQueue();
        logger_.LogGameInfo("Конец раунда. Пересборка очереди ходов.");
    }

    if (world_.GetRegistry().ContainAllies()) {
        logger_.LogGameInfo("Сражение окончено. Победа союзников.");
        return TurnResult::Victory;
    }

    logger_.LogGameInfo("Сражение окончено. Поражение союзников.");
    return TurnResult::Defeat;
}

void TurnManager::RefreshScreen(){
    SnapshotBuilder builder;
    Snapshot snapshot = builder.Build(world_, render_position_.value(), active_robot_, cfg_);
    render_.Show(snapshot); // notified вместо владения
}

RobotTurnResult TurnManager::RunTurn(Robot& robot){
    logger_.LogGameInfo("Начало хода робота ID: " + std::to_string(robot.GetID()));
    robot.OnTurnStart();
    if (!robot.CanMove()) {
        logger_.LogGameInfo("Робот ID: " + std::to_string(robot.GetID()) + " пропускает ход из-за статуса (замедление).");
        return RobotTurnResult::Continue;
    }
    
    while (robot.GetCurStamina() > 0 && !robot.HasNoHealth()){
        if (robot.IsPlayable()){
            if (!render_.GetCursor()) render_.SetCursor(cfg_.window_center, cfg_.window_height);
            active_robot_ = &robot;
            render_position_ = robot.GetCoords();
            RefreshScreen();

            logger_.LogGameInfo("Ожидание действия от Игрока (робот ID: " + std::to_string(robot.GetID()) + ").");
            ActionResult res = player_.Action(world_, robot, render_, input_, cfg_, logger_);
            if (res == ActionResult::Pause) return RobotTurnResult::Pause;
            if (res == ActionResult::Load) return RobotTurnResult::Load;
            if (res == ActionResult::Save) return RobotTurnResult::Save;
            render_position_ = robot.GetCoords(); 
        } else {
            logger_.LogGameInfo("Ход ИИ (робот ID: " + std::to_string(robot.GetID()) + ").");
            ai_.Action(world_, robot, logger_);
        }
        RefreshScreen();
    }
    render_.GetCursor().reset();

    return RobotTurnResult::Continue;
}
