#include "fixed_level_strategy.h"
#include "constants.h"
#include "level_generator.h"
#include "heal_ability.h"
#include "teleport_ability.h"
#include <fstream>
#include <sstream>
#include <random>

FixedLevelStrategy::FixedLevelStrategy() {
    EnsureDefaultFileExists(game_constants::kFixedLevelsFile);
    LoadLevelsFromFile(game_constants::kFixedLevelsFile);
}

void FixedLevelStrategy::EnsureDefaultFileExists(const std::string& filename) const {
    std::ifstream check(filename);
    if (check.good()) return;

    std::ofstream out(filename);
    if (!out.is_open()) return;

    out << "LEVEL 12 24\n";
    out << "########################\n";
    out << "#P.....S........~.....E#\n";
    out << "#..###..........~......#\n";
    out << "#..#.#....S............#\n";
    out << "#.........FF...........#\n";
    out << "#.........FF.......S...#\n";
    out << "#....~.................#\n";
    out << "#....~.....E...........#\n";
    out << "#..............###.....#\n";
    out << "#.......S......#.#....E#\n";
    out << "#......................#\n";
    out << "########################\n";

    out << "LEVEL 14 28\n";
    out << "############################\n";
    out << "#P....S.....###............#\n";
    out << "#...........#.#.....E......#\n";
    out << "#....~~...........S........#\n";
    out << "#....~~.....FF.............#\n";
    out << "#...........FF......###....#\n";
    out << "#..E................#.#....#\n";
    out << "#.......S..................#\n";
    out << "#.................S........#\n";
    out << "#......###.............E...#\n";
    out << "#......#.#......~~.........#\n";
    out << "#...............~~.........#\n";
    out << "#............E.............#\n";
    out << "############################\n";
}

void FixedLevelStrategy::LoadLevelsFromFile(const std::string& filename) {
    raw_maps_.clear();
    std::ifstream in(filename);
    if (!in.is_open()) return;

    std::string keyword;
    int h = 0;
    int w = 0;
    while (in >> keyword >> h >> w) {
        if (keyword != "LEVEL" ||
            h < game_constants::kMinMapDimension || h > game_constants::kMaxMapDimension ||
            w < game_constants::kMinMapDimension || w > game_constants::kMaxMapDimension) {
            break;
        }
        std::string dummy;
        std::getline(in, dummy);
        std::vector<std::string> rows;
        bool valid_block = true;
        for (int r = 0; r < h; ++r) {
            std::string line;
            if (!std::getline(in, line) || static_cast<int>(line.size()) < w) {
                valid_block = false;
                break;
            }
            rows.push_back(line.substr(0, static_cast<size_t>(w)));
        }
        if (valid_block) {
            raw_maps_.push_back(std::move(rows));
        } else {
            break;
        }
    }
}

bool FixedLevelStrategy::HasNextLevel(int next_level_index) const {
    return next_level_index >= 0 && next_level_index < static_cast<int>(raw_maps_.size());
}

int FixedLevelStrategy::TotalLevels() const {
    return static_cast<int>(raw_maps_.size());
}

std::string FixedLevelStrategy::GetModeName() const {
    return "Fixed Levels (" + std::to_string(raw_maps_.size()) + ")";
}

LevelData FixedLevelStrategy::CreateLevel(int level_index, const DifficultySettings& difficulty) {
    LevelData data;
    if (!HasNextLevel(level_index)) {
        data.valid = false;
        return data;
    }

    const auto& rows = raw_maps_[static_cast<size_t>(level_index)];
    int h = static_cast<int>(rows.size());
    int w = static_cast<int>(rows[0].size());
    data.map = MapData(h, w);

    LevelGenerator helper;
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<int> ab_dist(0, 1);

    std::vector<std::vector<bool>> factory_seen(
        static_cast<size_t>(h), std::vector<bool>(static_cast<size_t>(w), false));

    for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x) {
            char ch = rows[static_cast<size_t>(y)][static_cast<size_t>(x)];
            Cell& cell = data.map.get_cell(x, y);
            cell.ClearStatuses();
            cell.set_explored(false);
            cell.set_move_cost(game_constants::kDefaultMoveCost);

            if (ch == '#') {
                cell.set_passable(false);
            } else if (ch == 'F') {
                cell.set_passable(false);
                if (!factory_seen[static_cast<size_t>(y)][static_cast<size_t>(x)] &&
                    x + 1 < w && y + 1 < h &&
                    rows[static_cast<size_t>(y)][static_cast<size_t>(x + 1)] == 'F' &&
                    rows[static_cast<size_t>(y + 1)][static_cast<size_t>(x)] == 'F' &&
                    rows[static_cast<size_t>(y + 1)][static_cast<size_t>(x + 1)] == 'F') {
                    factory_seen[static_cast<size_t>(y)][static_cast<size_t>(x)] = true;
                    factory_seen[static_cast<size_t>(y)][static_cast<size_t>(x + 1)] = true;
                    factory_seen[static_cast<size_t>(y + 1)][static_cast<size_t>(x)] = true;
                    factory_seen[static_cast<size_t>(y + 1)][static_cast<size_t>(x + 1)] = true;
                    data.factories.emplace_back(x, y, game_constants::kDefaultSpawnInterval);
                }
            } else {
                cell.set_passable(true);
                if (ch == '~') {
                    cell.set_move_cost(game_constants::kDefaultSwampCost);
                } else if (ch == 'P') {
                    data.player.x = x;
                    data.player.y = y;
                } else if (ch == 'E') {
                    Robot enemy(true);
                    if (ab_dist(gen) == 0) {
                        enemy.AddAbility(std::make_unique<HealAbility>());
                    } else {
                        enemy.AddAbility(std::make_unique<TeleportAbility>());
                    }
                    enemy.ApplyDifficultyScaling(
                        difficulty.enemy_hp_multiplier(),
                        difficulty.enemy_damage_multiplier(),
                        difficulty.bonus_enemy_rank() + level_index);
                    data.enemies.push_back(PositionedRobot{std::move(enemy), x, y});
                } else if (ch == 'S') {
                    cell.AddStatus(helper.CreateRandomStatus(gen));
                }
            }
        }
    }

    data.valid = !data.enemies.empty();
    return data;
}