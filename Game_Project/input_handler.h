#pragma once
#include <string>
#include "command.h"
#include "key_bindings.h"
#include "i_logger.h"

class InputHandler {
public:
    bool LoadBindings(const std::string& filename, ILogger* logger, std::string& out_warning);
    Command ReadCommand() const;

private:
    KeyBindings bindings_;
};