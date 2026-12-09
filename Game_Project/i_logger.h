#pragma once
#include <string>
#include "log_level.h"

class ILogger {
public:
    virtual ~ILogger() = default;
    virtual void Log(LogLevel level, const std::string& message) = 0;
    virtual void SetEnabledMask(int mask) = 0;
    virtual int GetEnabledMask() const = 0;
};