#pragma once
#include "game_over_reason.h"

class GameEngine;

class IGameObserver {
public:
    virtual ~IGameObserver() = default;
    virtual void OnTurnFinished(const GameEngine& engine) = 0;
    virtual void OnGameOver(GameOverReason reason) = 0;
};