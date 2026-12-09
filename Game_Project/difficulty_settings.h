#pragma once
#include <string>
#include "difficulty_level.h"

class DifficultySettings {
public:
    explicit DifficultySettings(DifficultyLevel level = DifficultyLevel::kNormal, bool randomize_modifiers = true);

    DifficultyLevel level() const;
    double enemy_hp_multiplier() const;
    double enemy_damage_multiplier() const;
    int bonus_enemy_rank() const;

    bool single_ability_per_turn() const;
    bool random_status_each_turn() const;
    bool keep_statuses_between_levels() const;
    bool no_ability_upgrade_on_levelup() const;

    void SetCustomState(DifficultyLevel level,
                        double hp_mult,
                        double dmg_mult,
                        int rank_bonus,
                        bool single_ability,
                        bool random_status,
                        bool keep_statuses,
                        bool no_upgrade);

    std::string GetLevelName() const;
    std::string GetSummary() const;

private:
    DifficultyLevel level_ = DifficultyLevel::kNormal;
    double enemy_hp_multiplier_ = 1.0;
    double enemy_damage_multiplier_ = 1.0;
    int bonus_enemy_rank_ = 0;

    bool single_ability_per_turn_ = false;
    bool random_status_each_turn_ = false;
    bool keep_statuses_between_levels_ = false;
    bool no_ability_upgrade_on_levelup_ = false;
};