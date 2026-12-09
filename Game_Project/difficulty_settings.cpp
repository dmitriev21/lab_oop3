#include "difficulty_settings.h"
#include <vector>
#include <random>
#include <algorithm>
#include <numeric>

DifficultySettings::DifficultySettings(DifficultyLevel level, bool randomize_modifiers)
    : level_(level) {
    int modifier_count = 1;
    switch (level_) {
        case DifficultyLevel::kEasy:
            enemy_hp_multiplier_ = 0.8;
            enemy_damage_multiplier_ = 0.8;
            bonus_enemy_rank_ = 0;
            modifier_count = 1;
            break;
        case DifficultyLevel::kNormal:
            enemy_hp_multiplier_ = 1.0;
            enemy_damage_multiplier_ = 1.0;
            bonus_enemy_rank_ = 1;
            modifier_count = 2;
            break;
        case DifficultyLevel::kHard:
            enemy_hp_multiplier_ = 1.35;
            enemy_damage_multiplier_ = 1.3;
            bonus_enemy_rank_ = 2;
            modifier_count = 3;
            break;
    }

    if (randomize_modifiers) {
        std::vector<int> pool = {0, 1, 2, 3};
        static std::random_device rd;
        static std::mt19937 gen(rd());
        std::shuffle(pool.begin(), pool.end(), gen);
        for (int i = 0; i < modifier_count; ++i) {
            switch (pool[i]) {
                case 0:
                    single_ability_per_turn_ = true;
                    break;
                case 1:
                    random_status_each_turn_ = true;
                    break;
                case 2:
                    keep_statuses_between_levels_ = true;
                    break;
                case 3:
                    no_ability_upgrade_on_levelup_ = true;
                    break;
            }
        }
    }
}

DifficultyLevel DifficultySettings::level() const { return level_; }
double DifficultySettings::enemy_hp_multiplier() const { return enemy_hp_multiplier_; }
double DifficultySettings::enemy_damage_multiplier() const { return enemy_damage_multiplier_; }
int DifficultySettings::bonus_enemy_rank() const { return bonus_enemy_rank_; }

bool DifficultySettings::single_ability_per_turn() const { return single_ability_per_turn_; }
bool DifficultySettings::random_status_each_turn() const { return random_status_each_turn_; }
bool DifficultySettings::keep_statuses_between_levels() const { return keep_statuses_between_levels_; }
bool DifficultySettings::no_ability_upgrade_on_levelup() const { return no_ability_upgrade_on_levelup_; }

void DifficultySettings::SetCustomState(DifficultyLevel level,
                                        double hp_mult,
                                        double dmg_mult,
                                        int rank_bonus,
                                        bool single_ability,
                                        bool random_status,
                                        bool keep_statuses,
                                        bool no_upgrade) {
    level_ = level;
    enemy_hp_multiplier_ = hp_mult;
    enemy_damage_multiplier_ = dmg_mult;
    bonus_enemy_rank_ = rank_bonus;
    single_ability_per_turn_ = single_ability;
    random_status_each_turn_ = random_status;
    keep_statuses_between_levels_ = keep_statuses;
    no_ability_upgrade_on_levelup_ = no_upgrade;
}

std::string DifficultySettings::GetLevelName() const {
    switch (level_) {
        case DifficultyLevel::kEasy:
            return "Easy";
        case DifficultyLevel::kNormal:
            return "Normal";
        case DifficultyLevel::kHard:
            return "Hard";
    }
    return "Normal";
}

std::string DifficultySettings::GetSummary() const {
    std::string res = GetLevelName() + " | Modifiers: ";
    std::vector<std::string> active;
    if (single_ability_per_turn_) active.push_back("1 Ability/Turn");
    if (random_status_each_turn_) active.push_back("Random Status/Turn");
    if (keep_statuses_between_levels_) active.push_back("Keep Statuses");
    if (no_ability_upgrade_on_levelup_) active.push_back("No Ability Upgrade");
    if (active.empty()) {
        return res + "None";
    }
    for (size_t i = 0; i < active.size(); ++i) {
        if (i > 0) res += ", ";
        res += active[i];
    }
    return res;
}