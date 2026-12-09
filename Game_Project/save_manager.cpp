#include "save_manager.h"
#include "slow_status.h"
#include "overload_status.h"
#include "burn_status.h"
#include "shield_status.h"
#include "attack_boost_status.h"
#include "item_pickup_status.h"
#include "heal_ability.h"
#include "teleport_ability.h"
#include "around_attack_ability.h"
#include "ranged_attack_ability.h"
#include "health_item.h"
#include "energy_item.h"
#include "attack_boost_item.h"
#include <fstream>
#include <sstream>

bool SaveManager::SaveToFile(const std::string& filename,
                             const GameEngine& engine,
                             int current_level_index,
                             ILogger* logger) const {
    if (logger) {
        logger->Log(LogLevel::kProgramInfo, "Attempting to save game to " + filename);
    }

    std::ofstream out(filename);
    if (!out.is_open()) {
        if (logger) {
            logger->Log(LogLevel::kProgramError, "Failed to open save file for writing: " + filename);
        }
        return false;
    }

    const auto& diff = engine.difficulty();
    out << "ROBOT_GAME_SAVE_V3\n";
    out << current_level_index << ' '
        << engine.current_level_number() << ' '
        << engine.player_moves_left() << ' '
        << engine.abilities_used_this_turn() << '\n';

    out << static_cast<int>(diff.level()) << ' '
        << diff.enemy_hp_multiplier() << ' '
        << diff.enemy_damage_multiplier() << ' '
        << diff.bonus_enemy_rank() << ' '
        << diff.single_ability_per_turn() << ' '
        << diff.random_status_each_turn() << ' '
        << diff.keep_statuses_between_levels() << ' '
        << diff.no_ability_upgrade_on_levelup() << '\n';

    const auto& map = engine.map();
    out << map.height() << ' ' << map.width() << '\n';
    for (int y = 0; y < map.height(); ++y) {
        for (int x = 0; x < map.width(); ++x) {
            const Cell& cell = map.get_cell(x, y);
            out << cell.is_passable() << ' '
                << cell.move_cost() << ' '
                << cell.is_explored() << ' '
                << cell.statuses().size();
            for (const auto& st : cell.statuses()) {
                out << ' ' << st->Serialize();
            }
            out << '\n';
        }
    }

    auto write_robot = [&out](const PositionedRobot& pr) {
        const Robot& r = pr.robot;
        out << pr.x << ' ' << pr.y << ' '
            << r.current_hp() << ' ' << r.max_hp() << ' '
            << r.current_energy() << ' ' << r.max_energy() << ' '
            << r.current_xp() << ' ' << r.new_lvl_xp() << ' '
            << r.base_attack_dmg() << ' ' << r.lvl() << ' '
            << r.speed() << ' ' << r.vision_range() << '\n';

        out << r.statuses().size() << '\n';
        for (const auto& st : r.statuses()) {
            out << st->Serialize() << '\n';
        }

        out << r.abilities().size() << '\n';
        for (const auto& ab : r.abilities()) {
            out << ab->Serialize() << '\n';
        }

        if (r.inventory()) {
            out << r.inventory()->size() << '\n';
            for (const auto& item : r.inventory()->items()) {
                out << item->Serialize() << '\n';
            }
        } else {
            out << 0 << '\n';
        }
    };

    write_robot(engine.player());

    out << engine.enemies().size() << '\n';
    for (const auto& enemy : engine.enemies()) {
        write_robot(enemy);
    }

    out << engine.factories().size() << '\n';
    for (const auto& f : engine.factories()) {
        out << f.top_left_x() << ' ' << f.top_left_y() << ' '
            << f.spawn_interval() << ' ' << f.turns_counter() << '\n';
    }

    if (logger) {
        logger->Log(LogLevel::kProgramInfo, "Game saved successfully to " + filename);
    }
    return true;
}

std::unique_ptr<IStatus> SaveManager::ParseStatus(std::istream& in) const {
    std::string type;
    if (!(in >> type)) return nullptr;
    if (type == "SLOW") {
        int dur = 0;
        if (!(in >> dur) || dur <= 0) return nullptr;
        return std::make_unique<SlowStatus>(dur);
    }
    if (type == "OVERLOAD") {
        return std::make_unique<OverloadStatus>();
    }
    if (type == "BURN") {
        int dur = 0;
        int dmg = 0;
        if (!(in >> dur >> dmg) || dur <= 0 || dmg <= 0) return nullptr;
        return std::make_unique<BurnStatus>(dur, dmg);
    }
    if (type == "SHIELD") {
        int amt = 0;
        if (!(in >> amt) || amt <= 0) return nullptr;
        return std::make_unique<ShieldStatus>(amt);
    }
    if (type == "ATTACK_BOOST") {
        int dur = 0;
        int bonus = 0;
        if (!(in >> dur >> bonus) || dur <= 0 || bonus <= 0) return nullptr;
        return std::make_unique<AttackBoostStatus>(dur, bonus);
    }
    if (type == "ITEM_PICKUP") {
        return std::make_unique<ItemPickupStatus>();
    }
    return nullptr;
}

std::unique_ptr<IAbility> SaveManager::ParseAbility(std::istream& in) const {
    std::string type;
    if (!(in >> type)) return nullptr;
    if (type == "HEAL") {
        int heal = 0;
        int cost = 0;
        if (!(in >> heal >> cost) || heal <= 0 || cost <= 0) return nullptr;
        return std::make_unique<HealAbility>(heal, cost);
    }
    if (type == "TELEPORT") {
        int range = 0;
        int cost = 0;
        if (!(in >> range >> cost) || range <= 0 || cost <= 0) return nullptr;
        return std::make_unique<TeleportAbility>(range, cost);
    }
    if (type == "AROUND") {
        int dmg = 0;
        int rad = 0;
        int cost = 0;
        if (!(in >> dmg >> rad >> cost) || dmg <= 0 || rad <= 0 || cost <= 0) return nullptr;
        return std::make_unique<AroundAttackAbility>(dmg, rad, cost);
    }
    if (type == "RANGED") {
        int dmg = 0;
        int range = 0;
        int cost = 0;
        if (!(in >> dmg >> range >> cost) || dmg <= 0 || range <= 0 || cost <= 0) return nullptr;
        return std::make_unique<RangedAttackAbility>(dmg, range, cost);
    }
    return nullptr;
}

std::unique_ptr<IItem> SaveManager::ParseItem(std::istream& in) const {
    std::string type;
    if (!(in >> type)) return nullptr;
    if (type == "HEALTH_ITEM") {
        int val = 0;
        if (!(in >> val) || val <= 0) return nullptr;
        return std::make_unique<HealthItem>(val);
    }
    if (type == "ENERGY_ITEM") {
        int val = 0;
        if (!(in >> val) || val <= 0) return nullptr;
        return std::make_unique<EnergyItem>(val);
    }
    if (type == "ATTACK_ITEM") {
        int dur = 0;
        int bonus = 0;
        if (!(in >> dur >> bonus) || dur <= 0 || bonus <= 0) return nullptr;
        return std::make_unique<AttackBoostItem>(dur, bonus);
    }
    return nullptr;
}

bool SaveManager::ReadRobotBlock(std::istream& in, Robot& robot, int& out_x, int& out_y, bool allow_zero_hp) const {
    int cur_hp = 0;
    int max_hp = 0;
    int cur_en = 0;
    int max_en = 0;
    int cur_xp = 0;
    int next_xp = 0;
    int base_dmg = 0;
    int lvl = 0;
    int spd = 0;
    int vis = 0;

    if (!(in >> out_x >> out_y >> cur_hp >> max_hp >> cur_en >> max_en >>
          cur_xp >> next_xp >> base_dmg >> lvl >> spd >> vis)) {
        return false;
    }
    if (!allow_zero_hp && cur_hp <= 0) return false;
    if (!robot.RestoreState(cur_hp, max_hp, cur_en, max_en, cur_xp, next_xp, base_dmg, lvl, spd, vis)) {
        return false;
    }

    size_t st_count = 0;
    if (!(in >> st_count) || st_count > 32) return false;
    robot.ClearStatuses();
    for (size_t i = 0; i < st_count; ++i) {
        auto st = ParseStatus(in);
        if (!st) return false;
        robot.ApplyStatus(std::move(st));
    }

    size_t ab_count = 0;
    if (!(in >> ab_count) || ab_count > 10) return false;
    robot.ClearAbilities();
    for (size_t i = 0; i < ab_count; ++i) {
        auto ab = ParseAbility(in);
        if (!ab) return false;
        robot.AddAbility(std::move(ab));
    }

    size_t item_count = 0;
    if (!(in >> item_count) || item_count > 20) return false;
    if (robot.inventory()) {
        robot.inventory()->Clear();
    }
    for (size_t i = 0; i < item_count; ++i) {
        auto item = ParseItem(in);
        if (!item) return false;
        if (robot.inventory()) {
            robot.inventory()->AddItem(std::move(item));
        }
    }

    return true;
}

bool SaveManager::LoadFromFile(const std::string& filename,
                               GameEngine& engine,
                               int& out_level_index,
                               ILogger* logger) const {
    if (logger) {
        logger->Log(LogLevel::kProgramInfo, "Attempting to load game from " + filename);
    }

    std::ifstream in(filename);
    if (!in.is_open()) {
        if (logger) {
            logger->Log(LogLevel::kProgramError, "Load failed: save file not found (" + filename + ")");
        }
        return false;
    }

    std::string header;
    if (!(in >> header) || header != "ROBOT_GAME_SAVE_V3") {
        if (logger) {
            logger->Log(LogLevel::kProgramError, "Load failed: invalid save file header");
        }
        return false;
    }

    int lvl_idx = 0;
    int lvl_num = 0;
    int moves_left = 0;
    int ab_used = 0;
    if (!(in >> lvl_idx >> lvl_num >> moves_left >> ab_used) || lvl_idx < 0 || lvl_num <= 0 || moves_left < 0 || ab_used < 0) {
        if (logger) {
            logger->Log(LogLevel::kProgramError, "Load failed: corrupted level metadata");
        }
        return false;
    }

    int diff_int = 0;
    double hp_mult = 0.0;
    double dmg_mult = 0.0;
    int rank_bonus = 0;
    bool mod1 = false;
    bool mod2 = false;
    bool mod3 = false;
    bool mod4 = false;
    if (!(in >> diff_int >> hp_mult >> dmg_mult >> rank_bonus >> mod1 >> mod2 >> mod3 >> mod4) ||
        diff_int < 0 || diff_int > 2 || hp_mult <= 0.0 || dmg_mult <= 0.0 || rank_bonus < 0) {
        if (logger) {
            logger->Log(LogLevel::kProgramError, "Load failed: corrupted difficulty settings");
        }
        return false;
    }

    DifficultySettings temp_diff(static_cast<DifficultyLevel>(diff_int), false);
    temp_diff.SetCustomState(
        static_cast<DifficultyLevel>(diff_int), hp_mult, dmg_mult, rank_bonus, mod1, mod2, mod3, mod4);

    int h = 0;
    int w = 0;
    if (!(in >> h >> w) ||
        h < game_constants::kMinMapDimension || h > game_constants::kMaxMapDimension ||
        w < game_constants::kMinMapDimension || w > game_constants::kMaxMapDimension) {
        if (logger) {
            logger->Log(LogLevel::kProgramError, "Load failed: invalid map dimensions");
        }
        return false;
    }

    MapData temp_map(h, w);
    temp_map.ClearAllCellStatuses();
    for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x) {
            bool passable = false;
            int cost = 1;
            bool explored = false;
            size_t st_count = 0;
            if (!(in >> passable >> cost >> explored >> st_count) || cost < 1 || st_count > 2) {
                if (logger) {
                    logger->Log(LogLevel::kProgramError, "Load failed: invalid cell data");
                }
                return false;
            }
            Cell& c = temp_map.get_cell(x, y);
            c.set_passable(passable);
            c.set_move_cost(cost);
            c.set_explored(explored);
            for (size_t s = 0; s < st_count; ++s) {
                auto st = ParseStatus(in);
                if (!st) {
                    if (logger) {
                        logger->Log(LogLevel::kProgramError, "Load failed: invalid cell status token");
                    }
                    return false;
                }
                c.AddStatus(std::move(st));
            }
        }
    }

    PositionedRobot temp_player{Robot(false), 0, 0};
    if (!ReadRobotBlock(in, temp_player.robot, temp_player.x, temp_player.y, false) ||
        !temp_map.is_in_bounds(temp_player.x, temp_player.y) ||
        !temp_map.is_cell_passable(temp_player.x, temp_player.y)) {
        if (logger) {
            logger->Log(LogLevel::kProgramError, "Load failed: invalid player robot state or coordinates");
        }
        return false;
    }

    size_t enemy_count = 0;
    if (!(in >> enemy_count) || enemy_count > 200) {
        if (logger) {
            logger->Log(LogLevel::kProgramError, "Load failed: invalid enemy count");
        }
        return false;
    }

    std::vector<PositionedRobot> temp_enemies;
    for (size_t i = 0; i < enemy_count; ++i) {
        PositionedRobot enemy{Robot(true), 0, 0};
        if (!ReadRobotBlock(in, enemy.robot, enemy.x, enemy.y, true) ||
            !temp_map.is_in_bounds(enemy.x, enemy.y) ||
            !temp_map.is_cell_passable(enemy.x, enemy.y)) {
            if (logger) {
                logger->Log(LogLevel::kProgramError, "Load failed: invalid enemy robot state or coordinates");
            }
            return false;
        }
        temp_enemies.push_back(std::move(enemy));
    }

    size_t factory_count = 0;
    if (!(in >> factory_count) || factory_count > 50) {
        if (logger) {
            logger->Log(LogLevel::kProgramError, "Load failed: invalid factory count");
        }
        return false;
    }

    std::vector<RobotFactory> temp_factories;
    for (size_t i = 0; i < factory_count; ++i) {
        int fx = 0;
        int fy = 0;
        int interval = 0;
        int counter = 0;
        if (!(in >> fx >> fy >> interval >> counter) ||
            !temp_map.is_in_bounds(fx, fy) || interval <= 0 || counter < 0) {
            if (logger) {
                logger->Log(LogLevel::kProgramError, "Load failed: invalid factory parameters");
            }
            return false;
        }
        RobotFactory f(fx, fy, interval);
        f.set_turns_counter(counter);
        temp_factories.push_back(f);
    }

    out_level_index = lvl_idx;
    engine.RestoreFromSave(
        std::move(temp_map),
        std::move(temp_player),
        std::move(temp_enemies),
        std::move(temp_factories),
        temp_diff,
        moves_left,
        ab_used,
        lvl_num);

    if (logger) {
        logger->Log(LogLevel::kProgramInfo, "Game loaded successfully from " + filename);
    }
    return true;
}