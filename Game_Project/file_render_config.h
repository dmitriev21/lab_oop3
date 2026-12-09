#pragma once
#include <string>
#include <unordered_map>
#include "entity_visual.h"
#include "render_mode.h"
#include "standard_render_config.h"

class FileRenderConfig {
public:
    FileRenderConfig();
    EntityVisual GetEntityVisual(const std::string& entity_key, RenderMode mode) const;

private:
    StandardRenderConfig fallback_;
    std::unordered_map<std::string, EntityVisual> overrides_;

    void EnsureDefaultVisualFile(const std::string& filename) const;
    void LoadFromFile(const std::string& filename);
    std::string TranslateColorName(const std::string& color_name) const;
};