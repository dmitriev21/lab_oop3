#pragma once
#include <vector>

class Robot;
struct PositionedRobot;

class IGameContext {
public:
    virtual ~IGameContext() = default;

    virtual bool IsCellFreeAndPassable(int x, int y) const = 0;
    virtual void MoveRobot(Robot& robot, int target_x, int target_y) = 0;
    virtual std::vector<PositionedRobot*> GetRobotsInRadius(int center_x, int center_y, int radius) = 0;
    virtual PositionedRobot* GetRobotAt(int x, int y) = 0;
    virtual bool GetRobotCoords(const Robot& robot, int& out_x, int& out_y) const = 0;
};