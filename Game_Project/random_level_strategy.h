#pragma once
#include <string>
#include "level_data.h"
#include "level_generator.h"
#include "difficulty_settings.h"
#include "constants.h"

template <int LevelCount>
class RandomLevelStrategy {
public:
    bool HasNextLevel(int next_level_index) const {
        return next_level_index >= 0 && next_level_index < LevelCount;
    }

    int TotalLevels() const {
        return LevelCount;
    }

    std::string GetModeName() const {
        return "Random Levels (" + std::to_string(LevelCount) + ")";
    }

    LevelData CreateLevel(int level_index, const DifficultySettings& difficulty) {
        if (!HasNextLevel(level_index)) {
            LevelData invalid;
            invalid.valid = false;
            return invalid;
        }
        return generator_.Generate(
            game_constants::kDefaultMapHeight,
            game_constants::kDefaultMapWidth,
            level_index,
            difficulty);
    }

private:
    LevelGenerator generator_;
};