#include "shield_status.h"

ShieldStatus::ShieldStatus(int shield_amount)
    : shield_amount_(shield_amount > 0 ? shield_amount : 1) {}

StatusType ShieldStatus::GetType() const { return StatusType::kShield; }

std::string ShieldStatus::GetDescription() const {
    return "Shield (" + std::to_string(shield_amount_) + " HP)";
}

std::string ShieldStatus::Serialize() const {
    return "SHIELD " + std::to_string(shield_amount_);
}

std::unique_ptr<IStatus> ShieldStatus::Clone() const {
    return std::make_unique<ShieldStatus>(*this);
}

void ShieldStatus::OnTurnEnd(Robot&) {}

int ShieldStatus::ModifyIncomingDamage(int incoming_damage) {
    if (incoming_damage <= 0 || shield_amount_ <= 0) {
        return incoming_damage;
    }
    if (shield_amount_ >= incoming_damage) {
        shield_amount_ -= incoming_damage;
        return 0;
    }
    int remaining = incoming_damage - shield_amount_;
    shield_amount_ = 0;
    return remaining;
}

bool ShieldStatus::CanMove() const { return true; }
bool ShieldStatus::CanUseAbility() const { return true; }
bool ShieldStatus::IsExpired() const { return shield_amount_ <= 0; }

void ShieldStatus::Merge(const IStatus& other) {
    const auto& casted = static_cast<const ShieldStatus&>(other);
    shield_amount_ += casted.shield_amount_;
}