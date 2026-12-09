#pragma once

enum class Command {
    kMoveUp,
    kMoveDown,
    kMoveLeft,
    kMoveRight,
    kSkipTurn,
    kCastAbility1,
    kCastAbility2,
    kCastAbility3,
    kCastAbility4,
    kUseItem,
    kToggleRenderMode,
    kSaveGame,
    kLoadGame,
    kOpenMenu,
    kQuit,
    kUnknown
};