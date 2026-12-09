#pragma once
#include <vector>
#include "cell.h"

class MapData {
public:
    MapData(int height, int width);

    int height() const;
    int width() const;
    bool is_in_bounds(int x, int y) const;
    bool is_cell_passable(int x, int y) const;
    int cell_cost(int x, int y) const;

    Cell& get_cell(int x, int y);
    const Cell& get_cell(int x, int y) const;
    void set_cell_passable(int x, int y, bool passable);
    void ClearAllCellStatuses();

private:
    int height_ = 0;
    int width_ = 0;
    std::vector<Cell> grid_;

    int GetIndex(int x, int y) const;
};