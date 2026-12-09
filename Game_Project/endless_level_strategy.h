#pragma once
#include <string>
#include "level_data.h"
#include "level_generator.h"
#include "difficulty_settings.h"

class EndlessLevelStrategy {
public:
    bool HasNextLevel(int next_level_index) const;
    int TotalLevels() const;
    std::string GetModeName() const;
    LevelData CreateLevel(int level_index, const DifficultySettings& difficulty);

private:
    LevelGenerator generator_;
};