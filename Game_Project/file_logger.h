#pragma once
#include <string>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>
#include "i_logger.h"

template <typename StoragePolicy>
class FileLogger : public ILogger {
public:
    explicit FileLogger(int enabled_mask = 0) : enabled_mask_(enabled_mask) {}

    void SetEnabledMask(int mask) override {
        enabled_mask_ = mask;
    }

    int GetEnabledMask() const override {
        return enabled_mask_;
    }

    void Log(LogLevel level, const std::string& message) override {
        if ((enabled_mask_ & static_cast<int>(level)) == 0) {
            return;
        }
        std::string tag = "[UNKNOWN]";
        switch (level) {
            case LogLevel::kProgramInfo:
                tag = "[PROGRAM_INFO]";
                break;
            case LogLevel::kGameInfo:
                tag = "[GAME_INFO]";
                break;
            case LogLevel::kProgramError:
                tag = "[PROGRAM_ERROR]";
                break;
            case LogLevel::kGameError:
                tag = "[GAME_ERROR]";
                break;
        }
        auto now = std::chrono::system_clock::now();
        std::time_t now_time = std::chrono::system_clock::to_time_t(now);
        std::tm local_tm{};
        localtime_r(&now_time, &local_tm);
        std::ostringstream oss;
        oss << std::put_time(&local_tm, "%Y-%m-%d %H:%M:%S") << ' ' << tag << ' ' << message;
        policy_.Write(level, oss.str());
    }

private:
    int enabled_mask_ = 0;
    StoragePolicy policy_;
};