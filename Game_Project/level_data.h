#pragma once
#include <vector>
#include "map_data.h"
#include "positioned_robot.h"
#include "robot_factory.h"
#include "constants.h"

struct LevelData {
    MapData map{game_constants::kDefaultMapHeight, game_constants::kDefaultMapWidth};
    PositionedRobot player{Robot(false), 0, 0};
    std::vector<PositionedRobot> enemies;
    std::vector<RobotFactory> factories;
    bool valid = true;
};