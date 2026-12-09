#include "key_bindings.h"
#include <fstream>
#include <sstream>
#include <unordered_set>
#include <cctype>

KeyBindings::KeyBindings() {
    SetDefaults();
}

void KeyBindings::SetDefaults() {
    key_to_command_.clear();
    key_to_command_['w'] = Command::kMoveUp;
    key_to_command_['s'] = Command::kMoveDown;
    key_to_command_['a'] = Command::kMoveLeft;
    key_to_command_['d'] = Command::kMoveRight;
    key_to_command_[' '] = Command::kSkipTurn;
    key_to_command_['1'] = Command::kCastAbility1;
    key_to_command_['2'] = Command::kCastAbility2;
    key_to_command_['3'] = Command::kCastAbility3;
    key_to_command_['4'] = Command::kCastAbility4;
    key_to_command_['u'] = Command::kUseItem;
    key_to_command_['m'] = Command::kToggleRenderMode;
    key_to_command_['k'] = Command::kSaveGame;
    key_to_command_['l'] = Command::kLoadGame;
    key_to_command_['o'] = Command::kOpenMenu;
    key_to_command_['q'] = Command::kQuit;
}

bool KeyBindings::LoadFromFile(const std::string& filename, ILogger* logger, std::string& out_warning) {
    out_warning.clear();
    std::ifstream in(filename);
    if (!in.is_open()) {
        SetDefaults();
        out_warning = "Controls file '" + filename + "' not found. Using default key bindings.";
        if (logger) {
            logger->Log(LogLevel::kProgramError, out_warning);
        }
        return false;
    }

    static const std::unordered_map<std::string, Command> name_map = {
        {"MOVE_UP", Command::kMoveUp},
        {"MOVE_DOWN", Command::kMoveDown},
        {"MOVE_LEFT", Command::kMoveLeft},
        {"MOVE_RIGHT", Command::kMoveRight},
        {"SKIP_TURN", Command::kSkipTurn},
        {"ABILITY_1", Command::kCastAbility1},
        {"ABILITY_2", Command::kCastAbility2},
        {"ABILITY_3", Command::kCastAbility3},
        {"ABILITY_4", Command::kCastAbility4},
        {"USE_ITEM", Command::kUseItem},
        {"TOGGLE_MODE", Command::kToggleRenderMode},
        {"SAVE_GAME", Command::kSaveGame},
        {"LOAD_GAME", Command::kLoadGame},
        {"OPEN_MENU", Command::kOpenMenu},
        {"QUIT", Command::kQuit}
    };

    std::unordered_map<char, Command> parsed_keys;
    std::unordered_set<Command> assigned_commands;

    std::string line;
    while (std::getline(in, line)) {
        if (line.empty()) continue;
        std::istringstream iss(line);
        std::string cmd_name;
        std::string key_token;
        std::string extra;
        if (!(iss >> cmd_name >> key_token) || (iss >> extra)) {
            SetDefaults();
            out_warning = "Invalid line in controls config. Restored default key bindings.";
            if (logger) {
                logger->Log(LogLevel::kProgramError, out_warning);
            }
            return false;
        }

        auto cmd_it = name_map.find(cmd_name);
        if (cmd_it == name_map.end()) {
            SetDefaults();
            out_warning = "Unknown command '" + cmd_name + "' in controls config. Restored defaults.";
            if (logger) {
                logger->Log(LogLevel::kProgramError, out_warning);
            }
            return false;
        }

        char bound_key = 0;
        if (key_token == "SPACE") {
            bound_key = ' ';
        } else if (key_token.size() == 1) {
            bound_key = static_cast<char>(std::tolower(static_cast<unsigned char>(key_token[0])));
        } else {
            SetDefaults();
            out_warning = "Invalid key token '" + key_token + "' in controls config. Restored defaults.";
            if (logger) {
                logger->Log(LogLevel::kProgramError, out_warning);
            }
            return false;
        }

        Command cmd = cmd_it->second;
        if (assigned_commands.count(cmd) > 0) {
            SetDefaults();
            out_warning = "Duplicate command '" + cmd_name + "' in controls config. Restored defaults.";
            if (logger) {
                logger->Log(LogLevel::kProgramError, out_warning);
            }
            return false;
        }

        if (parsed_keys.count(bound_key) > 0) {
            SetDefaults();
            out_warning = "Duplicate key binding in controls config. Restored defaults.";
            if (logger) {
                logger->Log(LogLevel::kProgramError, out_warning);
            }
            return false;
        }

        assigned_commands.insert(cmd);
        parsed_keys[bound_key] = cmd;
    }

    if (assigned_commands.size() != name_map.size()) {
        SetDefaults();
        out_warning = "Incomplete controls config (missing commands). Restored default key bindings.";
        if (logger) {
            logger->Log(LogLevel::kProgramError, out_warning);
        }
        return false;
    }

    key_to_command_ = std::move(parsed_keys);
    if (logger) {
        logger->Log(LogLevel::kProgramInfo, "Custom key bindings loaded from " + filename);
    }
    return true;
}

Command KeyBindings::Resolve(char key) const {
    char normalized = static_cast<char>(std::tolower(static_cast<unsigned char>(key)));
    auto it = key_to_command_.find(normalized);
    if (it != key_to_command_.end()) {
        return it->second;
    }
    return Command::kUnknown;
}