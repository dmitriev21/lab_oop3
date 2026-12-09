#include "visibility_system.h"

bool VisibilitySystem::IsVisible(int observer_x, int observer_y, int vision_range, int target_x, int target_y) const {
    int dx = target_x - observer_x;
    int dy = target_y - observer_y;
    return (dx * dx + dy * dy) <= (vision_range * vision_range);
}

void VisibilitySystem::UpdateExplored(MapData& map, int observer_x, int observer_y, int vision_range) const {
    for (int y = 0; y < map.height(); ++y) {
        for (int x = 0; x < map.width(); ++x) {
            if (IsVisible(observer_x, observer_y, vision_range, x, y)) {
                map.get_cell(x, y).set_explored(true);
            }
        }
    }
}