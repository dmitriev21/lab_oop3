#include "burn_status.h"
#include "robot.h"

BurnStatus::BurnStatus(int duration, int damage_per_turn)
    : duration_(duration > 0 ? duration : 1),
      damage_per_turn_(damage_per_turn > 0 ? damage_per_turn : 1) {}

StatusType BurnStatus::GetType() const { return StatusType::kBurn; }

std::string BurnStatus::GetDescription() const {
    return "Burn (" + std::to_string(duration_) + " turns, " + std::to_string(damage_per_turn_) + " dmg)";
}

std::string BurnStatus::Serialize() const {
    return "BURN " + std::to_string(duration_) + " " + std::to_string(damage_per_turn_);
}

std::unique_ptr<IStatus> BurnStatus::Clone() const {
    return std::make_unique<BurnStatus>(*this);
}

void BurnStatus::OnTurnEnd(Robot& target) {
    if (duration_ > 0) {
        target.TakeDamage(damage_per_turn_);
        --duration_;
    }
}

int BurnStatus::ModifyIncomingDamage(int incoming_damage) {
    return incoming_damage;
}

bool BurnStatus::CanMove() const { return true; }
bool BurnStatus::CanUseAbility() const { return true; }
bool BurnStatus::IsExpired() const { return duration_ <= 0; }

void BurnStatus::Merge(const IStatus& other) {
    const auto& casted = static_cast<const BurnStatus&>(other);
    duration_ += casted.duration_;
    if (casted.damage_per_turn_ > damage_per_turn_) {
        damage_per_turn_ = casted.damage_per_turn_;
    }
}   