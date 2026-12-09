#include "standard_render_config.h"

EntityVisual StandardRenderConfig::GetEntityVisual(const std::string& entity_key, RenderMode mode) const {
    if (entity_key == "player") {
        return {'P', "\033[1;36m"};
    }
    if (entity_key == "enemy") {
        if (mode == RenderMode::kHighlightEnemies) {
            return {'E', "\033[1;41;37m"};
        }
        return {'E', "\033[1;31m"};
    }
    if (entity_key == "factory") {
        if (mode == RenderMode::kHighlightImpassable) {
            return {'F', "\033[1;43;30m"};
        }
        return {'F', "\033[1;35m"};
    }
    if (entity_key == "wall") {
        if (mode == RenderMode::kHighlightImpassable) {
            return {'#', "\033[1;43;30m"};
        }
        return {'#', "\033[0m"};
    }
    if (entity_key == "status_cell") {
        if (mode == RenderMode::kHighlightStatuses) {
            return {'?', "\033[1;45;37m"};
        }
        return {'.', "\033[0m"};
    }
    if (entity_key == "swamp") {
        return {'~', "\033[33m"};
    }
    return {'.', "\033[0m"};
}