#pragma once
#include <string>
#include <vector>
#include "level_data.h"
#include "difficulty_settings.h"

class FixedLevelStrategy {
public:
    FixedLevelStrategy();

    bool HasNextLevel(int next_level_index) const;
    int TotalLevels() const;
    std::string GetModeName() const;
    LevelData CreateLevel(int level_index, const DifficultySettings& difficulty);

private:
    std::vector<std::vector<std::string>> raw_maps_;

    void EnsureDefaultFileExists(const std::string& filename) const;
    void LoadLevelsFromFile(const std::string& filename);
};