#include "file_render_config.h"
#include "constants.h"
#include <fstream>
#include <sstream>

FileRenderConfig::FileRenderConfig() {
    EnsureDefaultVisualFile(game_constants::kVisualConfigFile);
    LoadFromFile(game_constants::kVisualConfigFile);
}

void FileRenderConfig::EnsureDefaultVisualFile(const std::string& filename) const {
    std::ifstream check(filename);
    if (check.good()) return;

    std::ofstream out(filename);
    if (!out.is_open()) return;

    out << "STANDARD player @ CYAN\n";
    out << "STANDARD enemy X RED\n";
    out << "STANDARD factory M MAGENTA\n";
    out << "STANDARD wall # WHITE\n";
    out << "STANDARD floor . DEFAULT\n";
    out << "STANDARD swamp ~ YELLOW\n";
    out << "HIGHLIGHT_ENEMIES enemy ! BG_RED\n";
    out << "HIGHLIGHT_IMPASSABLE wall # BG_YELLOW\n";
    out << "HIGHLIGHT_IMPASSABLE factory M BG_YELLOW\n";
    out << "HIGHLIGHT_STATUSES status_cell ? BG_MAGENTA\n";
}

std::string FileRenderConfig::TranslateColorName(const std::string& color_name) const {
    if (color_name == "RED") return "\033[1;31m";
    if (color_name == "GREEN") return "\033[1;32m";
    if (color_name == "YELLOW") return "\033[1;33m";
    if (color_name == "BLUE") return "\033[1;34m";
    if (color_name == "MAGENTA") return "\033[1;35m";
    if (color_name == "CYAN") return "\033[1;36m";
    if (color_name == "WHITE") return "\033[1;37m";
    if (color_name == "BG_RED") return "\033[1;41;37m";
    if (color_name == "BG_YELLOW") return "\033[1;43;30m";
    if (color_name == "BG_MAGENTA") return "\033[1;45;37m";
    return "\033[0m";
}

void FileRenderConfig::LoadFromFile(const std::string& filename) {
    std::ifstream in(filename);
    if (!in.is_open()) return;

    std::string mode_str;
    std::string entity_str;
    char symbol = '.';
    std::string color_str;
    while (in >> mode_str >> entity_str >> symbol >> color_str) {
        std::string composite_key = mode_str + ":" + entity_str;
        overrides_[composite_key] = EntityVisual{symbol, TranslateColorName(color_str)};
    }
}

EntityVisual FileRenderConfig::GetEntityVisual(const std::string& entity_key, RenderMode mode) const {
    std::string mode_prefix = "STANDARD";
    switch (mode) {
        case RenderMode::kStandard:
            mode_prefix = "STANDARD";
            break;
        case RenderMode::kHighlightEnemies:
            mode_prefix = "HIGHLIGHT_ENEMIES";
            break;
        case RenderMode::kHighlightImpassable:
            mode_prefix = "HIGHLIGHT_IMPASSABLE";
            break;
        case RenderMode::kHighlightStatuses:
            mode_prefix = "HIGHLIGHT_STATUSES";
            break;
    }

    auto it = overrides_.find(mode_prefix + ":" + entity_key);
    if (it != overrides_.end()) {
        return it->second;
    }
    auto std_it = overrides_.find("STANDARD:" + entity_key);
    if (std_it != overrides_.end()) {
        return std_it->second;
    }
    return fallback_.GetEntityVisual(entity_key, mode);
}