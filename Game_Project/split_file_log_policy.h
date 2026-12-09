#pragma once
#include <string>
#include "log_level.h"

class SplitFileLogPolicy {
public:
    SplitFileLogPolicy();
    void Write(LogLevel level, const std::string& formatted_line);

private:
    std::string info_file_path_;
    std::string error_file_path_;
};