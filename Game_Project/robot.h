#pragma once
#include <vector>
#include <memory>
#include "constants.h"
#include "status.h"
#include "ability.h"
#include "inventory.h"

class Robot {
public:
    explicit Robot(bool is_enemy_robot);

    Robot(const Robot& other);
    Robot& operator=(const Robot& other);
    Robot(Robot&& other) noexcept = default;
    Robot& operator=(Robot&& other) noexcept = default;
    ~Robot() = default;

    int current_hp() const;
    int max_hp() const;
    int current_energy() const;
    int max_energy() const;
    int current_xp() const;
    int new_lvl_xp() const;
    int lvl() const;
    int base_attack_dmg() const;
    int attack_dmg() const;
    int speed() const;
    bool is_enemy() const;
    bool is_dead() const;
    int vision_range() const;

    void AddHp(int value);
    void TakeDamage(int value);
    void AddXp(int value);
    void AddEnergy(int value);
    void RestoreEnergyTurn();
    void Interact(Robot& target);
    void set_speed(int value);
    void set_vision_range(int value);

    void AddAbility(std::unique_ptr<IAbility> ability);
    void ClearAbilities();
    bool HasAbility(AbilityType type) const;
    IAbility* GetAbility(size_t index);
    const std::vector<std::unique_ptr<IAbility>>& abilities() const;

    void ApplyStatus(std::unique_ptr<IStatus> status);
    void ClearStatuses();
    void ProcessStatusesTurn();
    bool CanMove() const;
    bool CanUseAbility();
    bool HasStatus(StatusType type) const;
    const std::vector<std::unique_ptr<IStatus>>& statuses() const;

    Inventory* inventory();
    const Inventory* inventory() const;

    bool pending_level_up() const;
    void ResetPendingLevelUp();
    void GrantFlatUpgradeOnLevelUp();

    void PrepareForNextLevel(bool keep_statuses);
    void ApplyDifficultyScaling(double hp_multiplier, double dmg_multiplier, int bonus_ranks);
    bool RestoreState(int current_hp,
                      int max_hp,
                      int current_energy,
                      int max_energy,
                      int current_xp,
                      int new_lvl_xp,
                      int base_attack_dmg,
                      int lvl,
                      int speed,
                      int vision_range);

private:
    int current_hp_ = game_constants::kDefaultMaximumHp;
    int max_hp_ = game_constants::kDefaultMaximumHp;
    int current_energy_ = game_constants::kDefaultMaximumEnergy;
    int max_energy_ = game_constants::kDefaultMaximumEnergy;
    int current_xp_ = 0;
    int new_lvl_xp_ = game_constants::kDefaultNewLevelXp;
    int attack_dmg_ = game_constants::kDefaultAttackDmg;
    int lvl_ = game_constants::kDefaultLvl;
    int speed_ = game_constants::kDefaultSpeed;
    int vision_range_ = game_constants::kDefaultVisionRange;
    bool is_enemy_ = false;

    std::vector<std::unique_ptr<IStatus>> statuses_;
    std::vector<std::unique_ptr<IAbility>> abilities_;
    std::unique_ptr<Inventory> inventory_ = nullptr;

    bool is_updating_statuses_ = false;
    bool pending_level_up_ = false;

    void UpdateLevel();
    void CleanExpiredStatuses();
};