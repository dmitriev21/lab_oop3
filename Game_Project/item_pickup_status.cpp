#include "item_pickup_status.h"
#include "robot.h"
#include "health_item.h"
#include "energy_item.h"
#include "attack_boost_item.h"
#include <random>

StatusType ItemPickupStatus::GetType() const { return StatusType::kItemPickup; }

std::string ItemPickupStatus::GetDescription() const {
    return "Item Pickup";
}

std::string ItemPickupStatus::Serialize() const {
    return "ITEM_PICKUP";
}

std::unique_ptr<IStatus> ItemPickupStatus::Clone() const {
    return std::make_unique<ItemPickupStatus>(*this);
}

void ItemPickupStatus::OnTurnEnd(Robot& target) {
    if (is_triggered_) return;
    is_triggered_ = true;

    if (target.is_enemy() || !target.inventory()) return;

    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(0, 2);

    std::unique_ptr<IItem> item;
    switch (dist(gen)) {
        case 0:
            item = std::make_unique<HealthItem>(40);
            break;
        case 1:
            item = std::make_unique<EnergyItem>(40);
            break;
        case 2:
        default:
            item = std::make_unique<AttackBoostItem>(3, 15);
            break;
    }
    target.inventory()->AddItem(std::move(item));
}

int ItemPickupStatus::ModifyIncomingDamage(int incoming_damage) { return incoming_damage; }
bool ItemPickupStatus::CanMove() const { return true; }
bool ItemPickupStatus::CanUseAbility() const { return true; }
bool ItemPickupStatus::IsExpired() const { return is_triggered_; }
void ItemPickupStatus::Merge(const IStatus&) {}