#pragma once
#include "status.h"

class ItemPickupStatus : public IStatus {
public:
    ItemPickupStatus() = default;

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
    bool is_triggered_ = false;
};