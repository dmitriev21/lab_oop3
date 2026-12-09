#include "teleport_ability.h"
#include "i_game_context.h"
#include "robot.h"
#include <cstdlib>
#include <algorithm>

TeleportAbility::TeleportAbility(int max_range, int energy_cost)
    : max_range_(max_range > 0 ? max_range : 5),
      energy_cost_(energy_cost > 0 ? energy_cost : 10) {}

AbilityType TeleportAbility::GetType() const { return AbilityType::kTeleport; }
std::string TeleportAbility::GetName() const { return "Teleport"; }

std::string TeleportAbility::Serialize() const {
    return "TELEPORT " + std::to_string(max_range_) + " " + std::to_string(energy_cost_);
}

int TeleportAbility::GetEnergyCost() const { return energy_cost_; }

bool TeleportAbility::Execute(IGameContext& context, Robot& caster, int target_x, int target_y) {
    if (caster.current_energy() < energy_cost_) return false;
    if (!caster.CanUseAbility()) return false;

    int caster_x = 0;
    int caster_y = 0;
    if (!context.GetRobotCoords(caster, caster_x, caster_y)) return false;

    int dx = std::abs(caster_x - target_x);
    int dy = std::abs(caster_y - target_y);
    if (std::max(dx, dy) > max_range_) return false;

    if (!context.IsCellFreeAndPassable(target_x, target_y)) return false;

    caster.AddEnergy(-energy_cost_);
    context.MoveRobot(caster, target_x, target_y);
    return true;
}

void TeleportAbility::Upgrade() {
    energy_cost_ = std::max(10, energy_cost_ - 10);
}

std::unique_ptr<IAbility> TeleportAbility::Clone() const {
    return std::make_unique<TeleportAbility>(*this);
}