#include "around_attack_ability.h"
#include "i_game_context.h"
#include "robot.h"
#include "positioned_robot.h"
#include "overload_status.h"

AroundAttackAbility::AroundAttackAbility(int damage, int radius, int energy_cost)
    : damage_(damage > 0 ? damage : 10),
      radius_(radius > 0 ? radius : 1),
      energy_cost_(energy_cost > 0 ? energy_cost : 10) {}

AbilityType AroundAttackAbility::GetType() const { return AbilityType::kAroundAttack; }
std::string AroundAttackAbility::GetName() const { return "Around Attack"; }

std::string AroundAttackAbility::Serialize() const {
    return "AROUND " + std::to_string(damage_) + " " + std::to_string(radius_) + " " + std::to_string(energy_cost_);
}

int AroundAttackAbility::GetEnergyCost() const { return energy_cost_; }

bool AroundAttackAbility::Execute(IGameContext& context, Robot& caster, int, int) {
    if (caster.current_energy() < energy_cost_) return false;
    if (!caster.CanUseAbility()) return false;

    int cx = 0;
    int cy = 0;
    if (!context.GetRobotCoords(caster, cx, cy)) return false;

    auto targets = context.GetRobotsInRadius(cx, cy, radius_);
    for (auto* target : targets) {
        if (&target->robot == &caster) continue;
        if (target->robot.is_enemy() == caster.is_enemy()) continue;
        target->robot.TakeDamage(damage_);
        target->robot.ApplyStatus(std::make_unique<OverloadStatus>());
    }

    caster.AddEnergy(-energy_cost_);
    return true;
}

void AroundAttackAbility::Upgrade() {
    radius_ += 1;
}

std::unique_ptr<IAbility> AroundAttackAbility::Clone() const {
    return std::make_unique<AroundAttackAbility>(*this);
}