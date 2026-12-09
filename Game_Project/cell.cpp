#include "cell.h"
#include "robot.h"
#include <algorithm>
#include <random>

Cell::Cell(bool walkable) : is_walkable_(walkable) {}

Cell::Cell(const Cell& other)
    : is_explored_(other.is_explored_),
      is_walkable_(other.is_walkable_),
      move_cost_(other.move_cost_) {
    for (const auto& status : other.statuses_) {
        if (status) statuses_.push_back(status->Clone());
    }
}

Cell& Cell::operator=(const Cell& other) {
    if (this == &other) return *this;
    is_explored_ = other.is_explored_;
    is_walkable_ = other.is_walkable_;
    move_cost_ = other.move_cost_;
    statuses_.clear();
    for (const auto& status : other.statuses_) {
        if (status) statuses_.push_back(status->Clone());
    }
    return *this;
}

bool Cell::is_passable() const { return is_walkable_; }
int Cell::move_cost() const { return move_cost_; }
bool Cell::is_explored() const { return is_explored_; }
void Cell::set_passable(bool passable) { is_walkable_ = passable; }
void Cell::set_move_cost(int cost) { move_cost_ = std::max(game_constants::kDefaultMoveCost, cost); }
void Cell::set_explored(bool is_explored) { is_explored_ = is_explored; }

void Cell::AddStatus(std::unique_ptr<IStatus> status) {
    if (status && statuses_.size() < 2) {
        statuses_.push_back(std::move(status));
    }
}

void Cell::ClearStatuses() {
    statuses_.clear();
}

const std::vector<std::unique_ptr<IStatus>>& Cell::statuses() const {
    return statuses_;
}

void Cell::ApplyToRobot(Robot& robot) {
    if (statuses_.empty()) return;

    for (const auto& status : statuses_) {
        robot.ApplyStatus(status->Clone());
    }

    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<size_t> dist(0, statuses_.size() - 1);
    size_t remove_idx = dist(gen);
    statuses_.erase(statuses_.begin() + static_cast<long>(remove_idx));
}