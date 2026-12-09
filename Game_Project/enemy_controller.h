#pragma once
#include <vector>
#include "map_data.h"
#include "positioned_robot.h"

class IGameContext;
class ILogger;

class EnemyController {
public:
    void ProcessTurn(std::vector<PositionedRobot>& enemies,
                     PositionedRobot& player,
                     MapData& map,
                     IGameContext& context,
                     ILogger* logger);

private:
    bool IsOccupiedByEnemy(const std::vector<PositionedRobot>& enemies, int x, int y) const;
    void TryCastEnemyAbilities(PositionedRobot& enemy,
                               const PositionedRobot& player,
                               IGameContext& context,
                               ILogger* logger);
};