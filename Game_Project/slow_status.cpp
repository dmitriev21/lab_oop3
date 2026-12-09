#include "slow_status.h"

SlowStatus::SlowStatus(int duration) : duration_(duration > 0 ? duration : 1) {}

StatusType SlowStatus::GetType() const { return StatusType::kSlow; }

std::string SlowStatus::GetDescription() const {
    return "Slow (" + std::to_string(duration_) + " turns)";
}

std::string SlowStatus::Serialize() const {
    return "SLOW " + std::to_string(duration_);
}

std::unique_ptr<IStatus> SlowStatus::Clone() const {
    return std::make_unique<SlowStatus>(*this);
}

void SlowStatus::OnTurnEnd(Robot&) {
    if (duration_ > 0) --duration_;
}

int SlowStatus::ModifyIncomingDamage(int incoming_damage) {
    return incoming_damage;
}

bool SlowStatus::CanMove() const { return false; }
bool SlowStatus::CanUseAbility() const { return true; }
bool SlowStatus::IsExpired() const { return duration_ <= 0; }

void SlowStatus::Merge(const IStatus& other) {
    const auto& casted = static_cast<const SlowStatus&>(other);
    duration_ += casted.duration_;
}