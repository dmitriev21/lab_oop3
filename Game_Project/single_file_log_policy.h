#pragma once
#include <string>
#include "log_level.h"

class SingleFileLogPolicy {
public:
    SingleFileLogPolicy();
    void Write(LogLevel level, const std::string& formatted_line);

private:
    std::string file_path_;
};