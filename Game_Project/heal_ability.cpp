#include "heal_ability.h"
#include "robot.h"
#include "shield_status.h"

HealAbility::HealAbility(int heal_amount, int energy_cost)
    : heal_amount_(heal_amount > 0 ? heal_amount : 10),
      energy_cost_(energy_cost > 0 ? energy_cost : 10) {}

AbilityType HealAbility::GetType() const { return AbilityType::kHeal; }
std::string HealAbility::GetName() const { return "Heal"; }

std::string HealAbility::Serialize() const {
    return "HEAL " + std::to_string(heal_amount_) + " " + std::to_string(energy_cost_);
}

int HealAbility::GetEnergyCost() const { return energy_cost_; }

bool HealAbility::Execute(IGameContext&, Robot& caster, int, int) {
    if (caster.current_energy() < energy_cost_) return false;
    if (!caster.CanUseAbility()) return false;

    caster.AddEnergy(-energy_cost_);
    int missing_hp = caster.max_hp() - caster.current_hp();
    if (heal_amount_ > missing_hp) {
        int overheal = heal_amount_ - missing_hp;
        caster.AddHp(missing_hp);
        caster.ApplyStatus(std::make_unique<ShieldStatus>(overheal));
    } else {
        caster.AddHp(heal_amount_);
    }
    return true;
}

void HealAbility::Upgrade() {
    heal_amount_ += 15;
}

std::unique_ptr<IAbility> HealAbility::Clone() const {
    return std::make_unique<HealAbility>(*this);
}