#pragma once

class RobotFactory {
public:
    RobotFactory(int top_left_x, int top_left_y, int spawn_interval);

    int top_left_x() const;
    int top_left_y() const;
    int bottom_right_x() const;
    int bottom_right_y() const;
    int spawn_interval() const;
    int turns_counter() const;
    void set_turns_counter(int value);

    bool Contains(int x, int y) const;
    bool Tick();

private:
    int top_left_x_ = 0;
    int top_left_y_ = 0;
    int bottom_right_x_ = 1;
    int bottom_right_y_ = 1;
    int spawn_interval_ = 5;
    int turns_counter_ = 0;
};