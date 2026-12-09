#include "single_file_log_policy.h"
#include "constants.h"
#include <fstream>

SingleFileLogPolicy::SingleFileLogPolicy()
    : file_path_(game_constants::kSingleLogFile) {}

void SingleFileLogPolicy::Write(LogLevel, const std::string& formatted_line) {
    std::ofstream out(file_path_, std::ios::app);
    if (out.is_open()) {
        out << formatted_line << '\n';
    }
}