#pragma once
#include <vector>
#include <memory>
#include <random>
#include "level_data.h"
#include "difficulty_settings.h"
#include "status.h"

class LevelGenerator {
public:
    LevelData Generate(int height,
                       int width,
                       int level_index,
                       const DifficultySettings& difficulty);

    std::unique_ptr<IStatus> CreateRandomStatus(std::mt19937& gen) const;

private:
    void SpawnPlayer(LevelData& data) const;
    void SpawnEnemies(LevelData& data,
                      int count,
                      int level_index,
                      const DifficultySettings& difficulty) const;
    void SpawnFactory(LevelData& data) const;
    bool IsOccupiedByEnemy(const std::vector<PositionedRobot>& enemies, int x, int y) const;
};