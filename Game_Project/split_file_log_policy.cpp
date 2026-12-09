#include "split_file_log_policy.h"
#include "constants.h"
#include <fstream>

SplitFileLogPolicy::SplitFileLogPolicy()
    : info_file_path_(game_constants::kInfoLogFile),
      error_file_path_(game_constants::kErrorLogFile) {}

void SplitFileLogPolicy::Write(LogLevel level, const std::string& formatted_line) {
    const std::string& target =
        (level == LogLevel::kProgramError || level == LogLevel::kGameError)
            ? error_file_path_
            : info_file_path_;
    std::ofstream out(target, std::ios::app);
    if (out.is_open()) {
        out << formatted_line << '\n';
    }
}