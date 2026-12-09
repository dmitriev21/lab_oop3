#include "endless_level_strategy.h"
#include "constants.h"

bool EndlessLevelStrategy::HasNextLevel(int) const {
    return true;
}

int EndlessLevelStrategy::TotalLevels() const {
    return -1;
}

std::string EndlessLevelStrategy::GetModeName() const {
    return "Endless Mode";
}

LevelData EndlessLevelStrategy::CreateLevel(int level_index, const DifficultySettings& difficulty) {
    return generator_.Generate(
        game_constants::kDefaultMapHeight,
        game_constants::kDefaultMapWidth,
        level_index,
        difficulty);
}