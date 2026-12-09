#include "ranged_attack_ability.h"
#include "i_game_context.h"
#include "robot.h"
#include "positioned_robot.h"
#include "burn_status.h"
#include <cstdlib>
#include <algorithm>

RangedAttackAbility::RangedAttackAbility(int damage, int max_range, int energy_cost)
    : damage_(damage > 0 ? damage : 10),
      max_range_(max_range > 0 ? max_range : 3),
      energy_cost_(energy_cost > 0 ? energy_cost : 10) {}

AbilityType RangedAttackAbility::GetType() const { return AbilityType::kRangedAttack; }
std::string RangedAttackAbility::GetName() const { return "Ranged Attack"; }

std::string RangedAttackAbility::Serialize() const {
    return "RANGED " + std::to_string(damage_) + " " + std::to_string(max_range_) + " " + std::to_string(energy_cost_);
}

int RangedAttackAbility::GetEnergyCost() const { return energy_cost_; }

bool RangedAttackAbility::Execute(IGameContext& context, Robot& caster, int target_x, int target_y) {
    if (caster.current_energy() < energy_cost_) return false;
    if (!caster.CanUseAbility()) return false;

    int cx = 0;
    int cy = 0;
    if (!context.GetRobotCoords(caster, cx, cy)) return false;

    int dx = std::abs(cx - target_x);
    int dy = std::abs(cy - target_y);
    if (std::max(dx, dy) > max_range_) return false;

    PositionedRobot* target = context.GetRobotAt(target_x, target_y);
    if (!target || &target->robot == &caster) return false;
    if (target->robot.is_enemy() == caster.is_enemy()) return false;

    caster.AddEnergy(-energy_cost_);
    target->robot.TakeDamage(damage_);
    target->robot.ApplyStatus(std::make_unique<BurnStatus>(3, 10));
    return true;
}

void RangedAttackAbility::Upgrade() {
    damage_ += 15;
}

std::unique_ptr<IAbility> RangedAttackAbility::Clone() const {
    return std::make_unique<RangedAttackAbility>(*this);
}