#pragma once
#include "status.h"

class AttackBoostStatus : public IStatus {
public:
    AttackBoostStatus(int duration, int bonus_damage);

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

    int bonus_damage() const;

private:
    int duration_ = 0;
    int bonus_damage_ = 0;
};