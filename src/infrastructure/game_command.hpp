#ifndef GAME_COMMAND_HPP
#define GAME_COMMAND_HPP

enum class GameCommand {
    MoveUp, MoveDown, MoveLeft, MoveRight,
    UseAbility1, UseAbility2, UseAbility3, UseAbility4,
    UseItem1, UseItem2, UseItem3,
    PickUpItem, 
    CursorUp, 
    CursorDown,
    CursorLeft, 
    CursorRight,
    Confirm, 
    Cancel,
    Pause, None,
    Load, Save,
    UpgradeMenu,
};

#endif