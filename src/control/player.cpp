#include "control/player.hpp"

ActionResult Player::Action(World& world, Robot& robot, Renderer& render, InputSystem& input, SnapshotConfig& cfg, ILogger& logger) {
    if (is_upgrading_) {
        render.ShowUpgradeMenu(robot.getUpgradeAbilityCost());
        GameCommand cmd = input.GetCommand();
        
        bool exit_menu = false;
        AbilityTypes target_type;

        switch (cmd) {
            case GameCommand::UseAbility1: target_type = AbilityTypes::AREA_STRIKE; break;
            case GameCommand::UseAbility2: target_type = AbilityTypes::RANGED_STRIKE; break;
            case GameCommand::UseAbility3: target_type = AbilityTypes::HEAL; break;
            case GameCommand::UseAbility4: target_type = AbilityTypes::TELEPORT; break;
            
            case GameCommand::Cancel: 
            case GameCommand::UpgradeMenu:
                is_upgrading_ = false;
                exit_menu = true; 
                break;
            default: break;
        }

        if (!exit_menu) {
            robot.UpgradeAbility(target_type);
        }
        return ActionResult::Continue;
    }

    
    GameCommand cmd = input.GetCommand();

    if (cmd == GameCommand::UpgradeMenu) {
        is_upgrading_ = true;
        return ActionResult::Continue;
    }

    if (cmd == GameCommand::Pause) {
        return ActionResult::Pause;
    }

    switch (cmd) {
        case GameCommand::Save:         return ActionResult::Save;
        case GameCommand::Load:         return ActionResult::Load;
        case GameCommand::CursorUp:     render.GetCursor()->MoveCursorUp(); break;
        case GameCommand::CursorDown:   render.GetCursor()->MoveCursorDown(); break;
        case GameCommand::CursorLeft:   render.GetCursor()->MoveCursorLeft(); break;
        case GameCommand::CursorRight:  render.GetCursor()->MoveCursorRight(); break;
    }

    switch (cmd) {
        case GameCommand::PickUpItem:
            if (robot.FindStatus(StatusType::Grasping)) {
                robot.DeleteStatus(StatusType::Grasping);
            } else {
                robot.addStatus(StatusType::Grasping);
            }
            return ActionResult::Continue;
        case GameCommand::UseItem1:
            robot.UseItem(ItemTypes::HealingPotion, logger);
            return ActionResult::Continue;
            
        case GameCommand::UseItem2:
            robot.UseItem(ItemTypes::EnergyPotion, logger);
            return ActionResult::Continue;
            
        case GameCommand::UseItem3:
            robot.UseItem(ItemTypes::StrengthPotion, logger);
            return ActionResult::Continue;

        default:
            break;
    }

    if (!is_targeting_) {
        switch (cmd) {
            case GameCommand::MoveUp:    robot.moveUp(world, logger); return ActionResult::Continue;
            case GameCommand::MoveDown:  robot.moveDown(world, logger); return ActionResult::Continue;
            case GameCommand::MoveLeft:  robot.moveLeft(world, logger); return ActionResult::Continue;
            case GameCommand::MoveRight: robot.moveRight(world, logger); return ActionResult::Continue;
            
            case GameCommand::UseAbility1:
            case GameCommand::UseAbility2:
            case GameCommand::UseAbility3:
            case GameCommand::UseAbility4:
                is_targeting_ = true;
                active_action_ = cmd;
                break;

            default: break;
        }
    } else {
        switch (cmd) {
            case GameCommand::Confirm: {
                Position_t cursor_pos = render.GetCursor()->GetPosition();
                
                int offset_x = cfg.window_width / 2;
                int offset_y = cfg.window_height / 2;
                Position_t robot_pos = robot.GetCoords();

                Position_t world_target = {
                    robot_pos.x - offset_x + cursor_pos.x,
                    robot_pos.y - offset_y + cursor_pos.y
                };
                
                ApplyAbility(world, robot, active_action_, world_target, logger);
                is_targeting_ = false;
                break;
            }
            case GameCommand::Cancel:
                is_targeting_ = false;
                break;

            default: break;
        }
    }
    return ActionResult::Continue;
}

void Player::ApplyAbility(World& world, Robot& robot, GameCommand cmd, Position_t target, ILogger& logger) {
    AbilityTypes type;
    if (cmd == GameCommand::UseAbility1) type = AbilityTypes::AREA_STRIKE;
    else if (cmd == GameCommand::UseAbility2) type = AbilityTypes::RANGED_STRIKE;
    else if (cmd == GameCommand::UseAbility3) type = AbilityTypes::HEAL;
    else if (cmd == GameCommand::UseAbility4) type = AbilityTypes::TELEPORT;
    else return;

    Ability* ability = robot.FindAbility(type);

    if (ability) {
        if (robot.GetCurEnergy() >= ability->GetAbilityCost()) {
            if (robot.CanCast()) {
                robot.SpendEnergy(ability->GetAbilityCost());
                bool success = ability->execute(world, robot, target);
                if (success) {
                    logger.LogGameInfo("Игрок успешно применил способность.");
                } else {
                    logger.LogGameError("Ошибка применения: нелегитимная цель (вне радиуса, стена или нет цели).");
                }
            }
        }
    }
}