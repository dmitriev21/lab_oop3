#pragma once
#include "ability.h"

class AroundAttackAbility : public IAbility {
public:
    explicit AroundAttackAbility(int damage = 35, int radius = 1, int energy_cost = 30);

    AbilityType GetType() const override;
    std::string GetName() const override;
    std::string Serialize() const override;
    int GetEnergyCost() const override;
    bool Execute(IGameContext& context, Robot& caster, int target_x, int target_y) override;
    void Upgrade() override;
    std::unique_ptr<IAbility> Clone() const override;

private:
    int damage_;
    int radius_;
    int energy_cost_;
};