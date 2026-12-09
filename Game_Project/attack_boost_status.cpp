#include "attack_boost_status.h"

AttackBoostStatus::AttackBoostStatus(int duration, int bonus_damage)
    : duration_(duration > 0 ? duration : 1),
      bonus_damage_(bonus_damage > 0 ? bonus_damage : 10) {}

StatusType AttackBoostStatus::GetType() const { return StatusType::kAttackBoost; }

std::string AttackBoostStatus::GetDescription() const {
    return "Attack Boost (+" + std::to_string(bonus_damage_) + " DMG, " + std::to_string(duration_) + " turns)";
}

std::string AttackBoostStatus::Serialize() const {
    return "ATTACK_BOOST " + std::to_string(duration_) + " " + std::to_string(bonus_damage_);
}

std::unique_ptr<IStatus> AttackBoostStatus::Clone() const {
    return std::make_unique<AttackBoostStatus>(*this);
}

void AttackBoostStatus::OnTurnEnd(Robot&) {
    if (duration_ > 0) --duration_;
}

int AttackBoostStatus::ModifyIncomingDamage(int incoming_damage) {
    return incoming_damage;
}

bool AttackBoostStatus::CanMove() const { return true; }
bool AttackBoostStatus::CanUseAbility() const { return true; }
bool AttackBoostStatus::IsExpired() const { return duration_ <= 0; }

void AttackBoostStatus::Merge(const IStatus& other) {
    const auto& casted = static_cast<const AttackBoostStatus&>(other);
    duration_ += casted.duration_;
    if (casted.bonus_damage_ > bonus_damage_) {
        bonus_damage_ = casted.bonus_damage_;
    }
}

int AttackBoostStatus::bonus_damage() const { return bonus_damage_; }