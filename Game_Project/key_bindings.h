#pragma once
#include <string>
#include <unordered_map>
#include "command.h"
#include "i_logger.h"

class KeyBindings {
public:
    KeyBindings();

    void SetDefaults();
    bool LoadFromFile(const std::string& filename, ILogger* logger, std::string& out_warning);
    Command Resolve(char key) const;

private:
    std::unordered_map<char, Command> key_to_command_;
};