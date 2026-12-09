#pragma once
#include <vector>
#include <memory>
#include "constants.h"
#include "status.h"

class Robot;

class Cell {
public:
    Cell() = default;
    explicit Cell(bool walkable);

    Cell(const Cell& other);
    Cell& operator=(const Cell& other);
    Cell(Cell&& other) noexcept = default;
    Cell& operator=(Cell&& other) noexcept = default;
    ~Cell() = default;

    bool is_passable() const;
    int move_cost() const;
    bool is_explored() const;

    void set_passable(bool walkable);
    void set_move_cost(int cost);
    void set_explored(bool explored);

    void AddStatus(std::unique_ptr<IStatus> status);
    void ClearStatuses();
    void ApplyToRobot(Robot& robot);
    const std::vector<std::unique_ptr<IStatus>>& statuses() const;

private:
    bool is_explored_ = false;
    bool is_walkable_ = true;
    int move_cost_ = game_constants::kDefaultMoveCost;
    std::vector<std::unique_ptr<IStatus>> statuses_;
};