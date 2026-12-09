#pragma once
#include "ability.h"

class TeleportAbility : public IAbility {
public:
    explicit TeleportAbility(int max_range = 5, int energy_cost = 35);

    AbilityType GetType() const override;
    std::string GetName() const override;
    std::string Serialize() const override;
    int GetEnergyCost() const override;
    bool Execute(IGameContext& context, Robot& caster, int target_x, int target_y) override;
    void Upgrade() override;
    std::unique_ptr<IAbility> Clone() const override;

private:
    int max_range_;
    int energy_cost_;
};