#include <cstdlib>
#include <ctime> 
#include <thread>
#include <chrono>
#include "control/ai.hpp"

#define NUMBER_OF_ACTION 6

void Ai::Action(World& world, Robot& robot, ILogger& logger){
    int random_action = 1 + ( rand() % NUMBER_OF_ACTION);
    Ability* ability = nullptr;

    int x_rand;
    int y_rand;

    switch (random_action)
    {
    case 1:
        logger.LogGameInfo("ИИ (ID: " + std::to_string(robot.GetID()) + ") принял решение двигаться ВВЕРХ.");
        robot.moveUp(world, logger);
        break;
    case 2:
        logger.LogGameInfo("ИИ (ID: " + std::to_string(robot.GetID()) + ") принял решение двигаться ВНИЗ.");
        robot.moveDown(world, logger);
        break;
    case 3:
        logger.LogGameInfo("ИИ (ID: " + std::to_string(robot.GetID()) + ") принял решение двигаться ВЛЕВО.");
        robot.moveLeft(world, logger);
        break;
    case 4:
        logger.LogGameInfo("ИИ (ID: " + std::to_string(robot.GetID()) + ") принял решение двигаться ВПРАВО.");
        robot.moveRight(world, logger);
        break;
    case 5:
        logger.LogGameInfo("ИИ (ID: " + std::to_string(robot.GetID()) + ") пытается использовать Лечение.");
        ability = robot.GetAbilityToCast(AbilityTypes::HEAL, logger);
        if (ability) {
            if (ability->execute(world, robot, {0, 0})) {
                logger.LogGameInfo("ИИ (ID: " + std::to_string(robot.GetID()) + ") успешно вылечился.");
            } else {
                logger.LogGameError("Ошибка ИИ: лечение не дало эффекта (полное здоровье).");
            }
        }
        break;

    case 6:
        logger.LogGameInfo("ИИ (ID: " + std::to_string(robot.GetID()) + ") пытается использовать Телепортацию.");
        ability = robot.GetAbilityToCast(AbilityTypes::TELEPORT, logger);
        x_rand = (rand() % 10) - 5;
        y_rand = (rand() % 10) - 5;
        
        if (ability) {
            if (ability->execute(world, robot, {x_rand, y_rand})) {
                logger.LogGameInfo("ИИ (ID: " + std::to_string(robot.GetID()) + ") успешно телепортировался.");
            } else {
                logger.LogGameError("Ошибка ИИ: нелегитимная цель для телепортации.");
            }
        }
        break;
    
    default:
        logger.LogGameInfo("ИИ (ID: " + std::to_string(robot.GetID()) + ") пропустил шаги хода.");
        robot.SetStamina(0);
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
}
