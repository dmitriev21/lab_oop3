#pragma once
#include "status.h"

class SlowStatus : public IStatus {
public:
    explicit SlowStatus(int duration);

    StatusType GetType() const override;
    std::string GetDescription() const override;
    std::string Serialize() const override;
    std::unique_ptr<IStatus> Clone() const override;

    void OnTurnEnd(Robot& target) override;
    int ModifyIncomingDamage(int incoming_damage) override;

    bool CanMove() const override;
    bool CanUseAbility() const override;

    bool IsExpired() const override;
    void Merge(const IStatus& other) override;

private:
    int duration_ = 0;
};