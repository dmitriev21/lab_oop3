#pragma once
#include "robot.h"

struct PositionedRobot {
    Robot robot{false};
    int x = 0;
    int y = 0;
};