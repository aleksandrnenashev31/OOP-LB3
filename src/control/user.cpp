#include "control/user.hpp"
#include <iostream>
#include <limits>

MenuAction User::GetMenuAction() {
    while (true) {
        char choice = input_.GetMenuInput();
        switch (choice) {
            case '1': return MenuAction::NewGame;
            case '2': return MenuAction::LoadGame;
            case '3': return MenuAction::ConfigureLogging;
            case '0': return MenuAction::Exit;
            case 27:  return MenuAction::Exit; // Esc
        }
    }
}

GameModeAction User::GetGameModeAction() {
    while (true) {
        char choice = input_.GetMenuInput();
        switch (choice) {
            case '1': return GameModeAction::Fixed;
            case '2': return GameModeAction::Random5;
            case '3': return GameModeAction::Infinite;
            case '0': return GameModeAction::Back;
            case 27:  return GameModeAction::Back;
        }
    }
}

PauseAction User::GetPauseAction() {
    while (true) {
        char choice = input_.GetMenuInput();
        switch (choice) {
            case '1': return PauseAction::Resume;
            case '2': return PauseAction::Save;
            case '3': return PauseAction::Load;
            case '0': return PauseAction::Exit;
            case 27:  return PauseAction::Resume;
        }
    }
}

std::string User::GetPath() {
    return input_.GetString();
}

char User::GetLoggingMenuAction() {
    return input_.GetMenuInput();
}