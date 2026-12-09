#pragma once
#include "status.h"

class BurnStatus : public IStatus {
public:
    BurnStatus(int duration, int damage_per_turn);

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
    int damage_per_turn_ = 0;
};