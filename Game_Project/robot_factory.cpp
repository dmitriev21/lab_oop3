#include "robot_factory.h"
#include <algorithm>

RobotFactory::RobotFactory(int top_left_x, int top_left_y, int spawn_interval)
    : top_left_x_(top_left_x),
      top_left_y_(top_left_y),
      bottom_right_x_(top_left_x + 1),
      bottom_right_y_(top_left_y + 1),
      spawn_interval_(std::max(1, spawn_interval)) {}

int RobotFactory::top_left_x() const { return top_left_x_; }
int RobotFactory::top_left_y() const { return top_left_y_; }
int RobotFactory::bottom_right_x() const { return bottom_right_x_; }
int RobotFactory::bottom_right_y() const { return bottom_right_y_; }
int RobotFactory::spawn_interval() const { return spawn_interval_; }
int RobotFactory::turns_counter() const { return turns_counter_; }

void RobotFactory::set_turns_counter(int value) {
    if (value >= 0) turns_counter_ = value;
}

bool RobotFactory::Contains(int x, int y) const {
    return x >= top_left_x_ && x <= bottom_right_x_ && y >= top_left_y_ && y <= bottom_right_y_;
}

bool RobotFactory::Tick() {
    ++turns_counter_;
    if (turns_counter_ >= spawn_interval_) {
        turns_counter_ = 0;
        return true;
    }
    return false;
}