#include "robot.h"
#include "attack_boost_status.h"
#include <algorithm>
#include <cmath>

Robot::Robot(bool is_enemy_robot) : is_enemy_(is_enemy_robot) {
    if (!is_enemy_robot) {
        attack_dmg_ = game_constants::kDefaultPlayerAttackDmg;
        speed_ = game_constants::kDefaultPlayerSpeed;
        inventory_ = std::make_unique<Inventory>();
    }
}

Robot::Robot(const Robot& other)
    : current_hp_(other.current_hp_),
      max_hp_(other.max_hp_),
      current_energy_(other.current_energy_),
      max_energy_(other.max_energy_),
      current_xp_(other.current_xp_),
      new_lvl_xp_(other.new_lvl_xp_),
      attack_dmg_(other.attack_dmg_),
      lvl_(other.lvl_),
      speed_(other.speed_),
      vision_range_(other.vision_range_),
      is_enemy_(other.is_enemy_),
      is_updating_statuses_(other.is_updating_statuses_),
      pending_level_up_(other.pending_level_up_) {
    for (const auto& status : other.statuses_) {
        if (status) statuses_.push_back(status->Clone());
    }
    for (const auto& ability : other.abilities_) {
        if (ability) abilities_.push_back(ability->Clone());
    }
    if (other.inventory_) {
        inventory_ = std::make_unique<Inventory>(*other.inventory_);
    }
}

Robot& Robot::operator=(const Robot& other) {
    if (this == &other) return *this;

    current_hp_ = other.current_hp_;
    max_hp_ = other.max_hp_;
    current_energy_ = other.current_energy_;
    max_energy_ = other.max_energy_;
    current_xp_ = other.current_xp_;
    new_lvl_xp_ = other.new_lvl_xp_;
    attack_dmg_ = other.attack_dmg_;
    lvl_ = other.lvl_;
    speed_ = other.speed_;
    vision_range_ = other.vision_range_;
    is_enemy_ = other.is_enemy_;
    is_updating_statuses_ = other.is_updating_statuses_;
    pending_level_up_ = other.pending_level_up_;

    statuses_.clear();
    for (const auto& status : other.statuses_) {
        if (status) statuses_.push_back(status->Clone());
    }

    abilities_.clear();
    for (const auto& ability : other.abilities_) {
        if (ability) abilities_.push_back(ability->Clone());
    }

    if (other.inventory_) {
        inventory_ = std::make_unique<Inventory>(*other.inventory_);
    } else {
        inventory_.reset();
    }

    return *this;
}

int Robot::current_hp() const { return current_hp_; }
int Robot::max_hp() const { return max_hp_; }
int Robot::current_energy() const { return current_energy_; }
int Robot::max_energy() const { return max_energy_; }
int Robot::current_xp() const { return current_xp_; }
int Robot::new_lvl_xp() const { return new_lvl_xp_; }
int Robot::lvl() const { return lvl_; }
int Robot::base_attack_dmg() const { return attack_dmg_; }

int Robot::attack_dmg() const {
    int total_dmg = attack_dmg_;
    for (const auto& st : statuses_) {
        if (st->GetType() == StatusType::kAttackBoost) {
            const auto* boost = static_cast<const AttackBoostStatus*>(st.get());
            total_dmg += boost->bonus_damage();
        }
    }
    return total_dmg;
}

bool Robot::is_enemy() const { return is_enemy_; }
bool Robot::is_dead() const { return current_hp_ <= 0; }
int Robot::speed() const { return speed_; }
int Robot::vision_range() const { return vision_range_; }

void Robot::set_vision_range(int value) {
    if (value >= 1) vision_range_ = value;
}

void Robot::set_speed(int value) {
    if (value > 0) speed_ = value;
}

void Robot::AddHp(int value) {
    if (value <= 0 || is_dead()) return;
    current_hp_ = std::min(max_hp_, current_hp_ + value);
}

void Robot::TakeDamage(int value) {
    if (value <= 0 || is_dead()) return;

    int damage_after_shields = value;
    for (auto& status : statuses_) {
        damage_after_shields = status->ModifyIncomingDamage(damage_after_shields);
        if (damage_after_shields <= 0) break;
    }

    current_hp_ = std::max(0, current_hp_ - damage_after_shields);

    if (!is_updating_statuses_) {
        CleanExpiredStatuses();
    }
}

void Robot::AddEnergy(int value) {
    current_energy_ = std::clamp(current_energy_ + value, 0, max_energy_);
}

void Robot::RestoreEnergyTurn() {
    AddEnergy(game_constants::kDefaultEnergyToRestore);
}

void Robot::AddXp(int value) {
    if (value <= 0 || is_enemy_) return;
    current_xp_ += value;
    UpdateLevel();
}

void Robot::UpdateLevel() {
    while (current_xp_ >= new_lvl_xp_) {
        current_xp_ -= new_lvl_xp_;
        lvl_++;
        max_hp_ += game_constants::kDefaultHpValueForNewLvl;
        max_energy_ += game_constants::kDefaultEnergyValueForNewLvl;
        current_hp_ = max_hp_;
        current_energy_ = max_energy_;
        new_lvl_xp_ += game_constants::kDefaultValueXpForNewLvl;
        attack_dmg_ += game_constants::kDefaultValueDmgForNewLvl;
        pending_level_up_ = true;
    }
}

void Robot::Interact(Robot& target) {
    if (is_enemy_ != target.is_enemy_) {
        target.TakeDamage(attack_dmg());
    } else {
        target.AddHp(game_constants::kDefaultValueToHealAlly);
    }
}

void Robot::AddAbility(std::unique_ptr<IAbility> ability) {
    if (ability) {
        abilities_.push_back(std::move(ability));
    }
}

void Robot::ClearAbilities() {
    abilities_.clear();
}

bool Robot::HasAbility(AbilityType type) const {
    for (const auto& ab : abilities_) {
        if (ab->GetType() == type) return true;
    }
    return false;
}

IAbility* Robot::GetAbility(size_t index) {
    if (index >= abilities_.size()) return nullptr;
    return abilities_[index].get();
}

const std::vector<std::unique_ptr<IAbility>>& Robot::abilities() const {
    return abilities_;
}

void Robot::ApplyStatus(std::unique_ptr<IStatus> status) {
    if (!status) return;
    for (auto& existing : statuses_) {
        if (existing->GetType() == status->GetType()) {
            existing->Merge(*status);
            return;
        }
    }
    statuses_.push_back(std::move(status));
}

void Robot::ClearStatuses() {
    statuses_.clear();
}

void Robot::ProcessStatusesTurn() {
    is_updating_statuses_ = true;
    for (size_t i = 0; i < statuses_.size(); ++i) {
        statuses_[i]->OnTurnEnd(*this);
    }
    is_updating_statuses_ = false;
    CleanExpiredStatuses();
}

bool Robot::CanMove() const {
    for (const auto& status : statuses_) {
        if (!status->CanMove()) return false;
    }
    return true;
}

bool Robot::CanUseAbility() {
    bool can_use = true;
    for (auto& status : statuses_) {
        if (!status->CanUseAbility()) {
            can_use = false;
        }
    }
    CleanExpiredStatuses();
    return can_use;
}

bool Robot::HasStatus(StatusType type) const {
    for (const auto& status : statuses_) {
        if (status->GetType() == type) return true;
    }
    return false;
}

const std::vector<std::unique_ptr<IStatus>>& Robot::statuses() const {
    return statuses_;
}

Inventory* Robot::inventory() { return inventory_.get(); }
const Inventory* Robot::inventory() const { return inventory_.get(); }

void Robot::CleanExpiredStatuses() {
    statuses_.erase(
        std::remove_if(statuses_.begin(), statuses_.end(),
                       [](const std::unique_ptr<IStatus>& s) { return s->IsExpired(); }),
        statuses_.end());
}

bool Robot::pending_level_up() const { return pending_level_up_; }
void Robot::ResetPendingLevelUp() { pending_level_up_ = false; }

void Robot::GrantFlatUpgradeOnLevelUp() {
    attack_dmg_ += 5;
    max_hp_ += 10;
    current_hp_ = max_hp_;
}

void Robot::PrepareForNextLevel(bool keep_statuses) {
    current_energy_ = max_energy_;
    if (!keep_statuses) {
        statuses_.clear();
    }
    pending_level_up_ = false;
}

void Robot::ApplyDifficultyScaling(double hp_multiplier, double dmg_multiplier, int bonus_ranks) {
    if (bonus_ranks > 0) {
        lvl_ += bonus_ranks;
        max_hp_ += bonus_ranks * game_constants::kDefaultHpValueForNewLvl;
        max_energy_ += bonus_ranks * game_constants::kDefaultEnergyValueForNewLvl;
        attack_dmg_ += bonus_ranks * (game_constants::kDefaultValueDmgForNewLvl / 2);
    }
    max_hp_ = std::max(10, static_cast<int>(std::round(max_hp_ * hp_multiplier)));
    current_hp_ = max_hp_;
    current_energy_ = max_energy_;
    attack_dmg_ = std::max(5, static_cast<int>(std::round(attack_dmg_ * dmg_multiplier)));
}

bool Robot::RestoreState(int current_hp,
                         int max_hp,
                         int current_energy,
                         int max_energy,
                         int current_xp,
                         int new_lvl_xp,
                         int base_attack_dmg,
                         int lvl,
                         int speed,
                         int vision_range) {
    if (max_hp <= 0 || current_hp < 0 || current_hp > max_hp) return false;
    if (max_energy <= 0 || current_energy < 0 || current_energy > max_energy) return false;
    if (current_xp < 0 || new_lvl_xp <= 0 || base_attack_dmg <= 0 || lvl <= 0 || speed <= 0 || vision_range <= 0) {
        return false;
    }
    current_hp_ = current_hp;
    max_hp_ = max_hp;
    current_energy_ = current_energy;
    max_energy_ = max_energy;
    current_xp_ = current_xp;
    new_lvl_xp_ = new_lvl_xp;
    attack_dmg_ = base_attack_dmg;
    lvl_ = lvl;
    speed_ = speed;
    vision_range_ = vision_range;
    return true;
}