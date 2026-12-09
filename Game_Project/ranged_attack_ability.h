#pragma once
#include "ability.h"

class RangedAttackAbility : public IAbility {
public:
    explicit RangedAttackAbility(int damage = 40, int max_range = 3, int energy_cost = 25);

    AbilityType GetType() const override;
    std::string GetName() const override;
    std::string Serialize() const override;
    int GetEnergyCost() const override;
    bool Execute(IGameContext& context, Robot& caster, int target_x, int target_y) override;
    void Upgrade() override;
    std::unique_ptr<IAbility> Clone() const override;

private:
    int damage_;
    int max_range_;
    int energy_cost_;
};