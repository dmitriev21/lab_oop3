#include "level_generator.h"
#include "constants.h"
#include "slow_status.h"
#include "overload_status.h"
#include "burn_status.h"
#include "shield_status.h"
#include "item_pickup_status.h"
#include "heal_ability.h"
#include "teleport_ability.h"
#include <algorithm>

std::unique_ptr<IStatus> LevelGenerator::CreateRandomStatus(std::mt19937& gen) const {
    std::uniform_int_distribution<int> type_dist(0, 4);
    switch (type_dist(gen)) {
        case 0:
            return std::make_unique<SlowStatus>(game_constants::kDefaultSlowDuration);
        case 1:
            return std::make_unique<OverloadStatus>();
        case 2:
            return std::make_unique<BurnStatus>(game_constants::kDefaultBurnDuration, game_constants::kDefaultBurnDamage);
        case 3:
            return std::make_unique<ShieldStatus>(game_constants::kDefaultShieldAmount);
        case 4:
        default:
            return std::make_unique<ItemPickupStatus>();
    }
}

LevelData LevelGenerator::Generate(int height,
                                   int width,
                                   int level_index,
                                   const DifficultySettings& difficulty) {
    LevelData data;
    data.map = MapData(height, width);
    SpawnPlayer(data);
    SpawnFactory(data);

    int enemies_count = game_constants::kDefaultEnemiesNumber + level_index;
    SpawnEnemies(data, enemies_count, level_index, difficulty);

    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<int> prob_dist(1, 100);

    int single_chance = std::min(35, 12 + level_index * 4);
    int double_chance = std::min(15, 3 + level_index * 2);

    for (int y = 0; y < data.map.height(); ++y) {
        for (int x = 0; x < data.map.width(); ++x) {
            if (!data.map.is_cell_passable(x, y)) continue;
            if (x == data.player.x && y == data.player.y) continue;

            int roll = prob_dist(gen);
            int status_count = 0;
            if (roll <= double_chance) {
                status_count = 2;
            } else if (roll <= double_chance + single_chance) {
                status_count = 1;
            }

            for (int s = 0; s < status_count; ++s) {
                data.map.get_cell(x, y).AddStatus(CreateRandomStatus(gen));
            }
        }
    }

    data.valid = true;
    return data;
}

void LevelGenerator::SpawnPlayer(LevelData& data) const {
    data.player.x = data.map.width() / 2;
    data.player.y = data.map.height() / 2;
}

void LevelGenerator::SpawnEnemies(LevelData& data,
                                  int count,
                                  int level_index,
                                  const DifficultySettings& difficulty) const {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist_x(1, data.map.width() - game_constants::kWallGapForEnemy);
    std::uniform_int_distribution<int> dist_y(1, data.map.height() - game_constants::kWallGapForEnemy);
    std::uniform_int_distribution<int> ab_dist(0, 1);

    for (int i = 0; i < count; ++i) {
        int x = 0;
        int y = 0;
        do {
            x = dist_x(gen);
            y = dist_y(gen);
        } while (!data.map.is_cell_passable(x, y) ||
                 (x == data.player.x && y == data.player.y) ||
                 IsOccupiedByEnemy(data.enemies, x, y));

        Robot enemy_robot(true);
        if (ab_dist(gen) == 0) {
            enemy_robot.AddAbility(std::make_unique<HealAbility>());
        } else {
            enemy_robot.AddAbility(std::make_unique<TeleportAbility>());
        }
        enemy_robot.ApplyDifficultyScaling(
            difficulty.enemy_hp_multiplier(),
            difficulty.enemy_damage_multiplier(),
            difficulty.bonus_enemy_rank() + level_index);

        data.enemies.push_back(PositionedRobot{std::move(enemy_robot), x, y});
    }
}

void LevelGenerator::SpawnFactory(LevelData& data) const {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist_x(1, data.map.width() - game_constants::kWallGapForFactory);
    std::uniform_int_distribution<int> dist_y(1, data.map.height() - game_constants::kWallGapForFactory);

    int x = 0;
    int y = 0;
    bool is_valid_spot = false;
    while (!is_valid_spot) {
        x = dist_x(gen);
        y = dist_y(gen);
        is_valid_spot = true;
        for (int dy = y; dy <= y + 1; ++dy) {
            for (int dx = x; dx <= x + 1; ++dx) {
                if (!data.map.is_cell_passable(dx, dy) || (dx == data.player.x && dy == data.player.y)) {
                    is_valid_spot = false;
                    break;
                }
            }
            if (!is_valid_spot) break;
        }
    }
    for (int dy = y; dy <= y + 1; ++dy) {
        for (int dx = x; dx <= x + 1; ++dx) {
            data.map.set_cell_passable(dx, dy, false);
        }
    }
    data.factories.emplace_back(x, y, game_constants::kDefaultSpawnInterval);
}

bool LevelGenerator::IsOccupiedByEnemy(const std::vector<PositionedRobot>& enemies, int x, int y) const {
    for (const auto& enemy : enemies) {
        if (enemy.x == x && enemy.y == y) return true;
    }
    return false;
}