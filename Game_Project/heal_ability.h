#pragma once
#include "ability.h"

class HealAbility : public IAbility {
public:
    explicit HealAbility(int heal_amount = 30, int energy_cost = 25);

    AbilityType GetType() const override;
    std::string GetName() const override;
    std::string Serialize() const override;
    int GetEnergyCost() const override;
    bool Execute(IGameContext& context, Robot& caster, int target_x, int target_y) override;
    void Upgrade() override;
    std::unique_ptr<IAbility> Clone() const override;

private:
    int heal_amount_;
    int energy_cost_;
};