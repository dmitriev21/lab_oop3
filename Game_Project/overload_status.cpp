#include "overload_status.h"

StatusType OverloadStatus::GetType() const { return StatusType::kOverload; }

std::string OverloadStatus::GetDescription() const {
    return "Overload (blocks next ability)";
}

std::string OverloadStatus::Serialize() const {
    return "OVERLOAD";
}

std::unique_ptr<IStatus> OverloadStatus::Clone() const {
    return std::make_unique<OverloadStatus>(*this);
}

void OverloadStatus::OnTurnEnd(Robot&) {}

int OverloadStatus::ModifyIncomingDamage(int incoming_damage) {
    return incoming_damage;
}

bool OverloadStatus::CanMove() const { return true; }

bool OverloadStatus::CanUseAbility() const {
    if (!is_consumed_) {
        is_consumed_ = true;
        return false;
    }
    return true;
}

bool OverloadStatus::IsExpired() const { return is_consumed_; }

void OverloadStatus::Merge(const IStatus&) {}