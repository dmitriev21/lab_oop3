#include "map_data.h"
#include "constants.h"
#include <stdexcept>
#include <random>

MapData::MapData(int height, int width) : height_(height), width_(width) {
    if (height < game_constants::kMinMapDimension || height > game_constants::kMaxMapDimension ||
        width < game_constants::kMinMapDimension || width > game_constants::kMaxMapDimension) {
        throw std::invalid_argument("Invalid map dimensions");
    }

    grid_.resize(height_ * width_, Cell(true));

    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(0, 99);

    for (int y = 0; y < height_; ++y) {
        for (int x = 0; x < width_; ++x) {
            if (x == 0 || y == 0 || x == width_ - 1 || y == height_ - 1) {
                grid_[GetIndex(x, y)].set_passable(false);
                continue;
            }
            if (x == width_ / 2 && y == height_ / 2) continue;

            int roll = dist(gen);
            if (roll < game_constants::kWallSpawnModulo) {
                grid_[GetIndex(x, y)].set_passable(false);
            } else if (roll < game_constants::kWallSpawnModulo + game_constants::kSwampSpawnModulo) {
                grid_[GetIndex(x, y)].set_move_cost(game_constants::kDefaultSwampCost);
            }
        }
    }
}

int MapData::height() const { return height_; }
int MapData::width() const { return width_; }

bool MapData::is_in_bounds(int x, int y) const {
    return x >= 0 && x < width_ && y >= 0 && y < height_;
}

int MapData::GetIndex(int x, int y) const {
    return y * width_ + x;
}

bool MapData::is_cell_passable(int x, int y) const {
    if (!is_in_bounds(x, y)) return false;
    return grid_[GetIndex(x, y)].is_passable();
}

int MapData::cell_cost(int x, int y) const {
    if (!is_in_bounds(x, y)) return game_constants::kDefaultMoveCost;
    return grid_[GetIndex(x, y)].move_cost();
}

Cell& MapData::get_cell(int x, int y) {
    if (!is_in_bounds(x, y)) throw std::out_of_range("Cell out of bounds");
    return grid_[GetIndex(x, y)];
}

const Cell& MapData::get_cell(int x, int y) const {
    if (!is_in_bounds(x, y)) throw std::out_of_range("Cell out of bounds");
    return grid_[GetIndex(x, y)];
}

void MapData::set_cell_passable(int x, int y, bool passable) {
    if (is_in_bounds(x, y)) {
        grid_[GetIndex(x, y)].set_passable(passable);
    }
}

void MapData::ClearAllCellStatuses() {
    for (auto& cell : grid_) {
        cell.ClearStatuses();
    }
}