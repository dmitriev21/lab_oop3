#pragma once
#include "map_data.h"

class VisibilitySystem {
public:
    bool IsVisible(int observer_x, int observer_y, int vision_range, int target_x, int target_y) const;
    void UpdateExplored(MapData& map, int observer_x, int observer_y, int vision_range) const;
};