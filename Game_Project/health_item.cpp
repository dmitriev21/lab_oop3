#include "health_item.h"
#include "robot.h"

HealthItem::HealthItem(int heal_value)
    : heal_value_(heal_value > 0 ? heal_value : 20) {}

std::string HealthItem::GetName() const {
    return "Repair Kit (+" + std::to_string(heal_value_) + " HP)";
}

std::string HealthItem::Serialize() const {
    return "HEALTH_ITEM " + std::to_string(heal_value_);
}

bool HealthItem::Apply(Robot& target) {
    if (target.current_hp() >= target.max_hp()) return false;
    target.AddHp(heal_value_);
    return true;
}

std::unique_ptr<IItem> HealthItem::Clone() const {
    return std::make_unique<HealthItem>(*this);
}