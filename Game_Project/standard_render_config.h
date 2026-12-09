#pragma once
#include <string>
#include "entity_visual.h"
#include "render_mode.h"

class StandardRenderConfig {
public:
    EntityVisual GetEntityVisual(const std::string& entity_key, RenderMode mode) const;
};