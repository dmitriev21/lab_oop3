#include "attack_boost_item.h"
#include "robot.h"
#include "attack_boost_status.h"

AttackBoostItem::AttackBoostItem(int duration, int bonus_damage)
    : duration_(duration > 0 ? duration : 1),
      bonus_damage_(bonus_damage > 0 ? bonus_damage : 10) {}

std::string AttackBoostItem::GetName() const {
    return "Overdrive (+" + std::to_string(bonus_damage_) + " DMG, " + std::to_string(duration_) + "t)";
}

std::string AttackBoostItem::Serialize() const {
    return "ATTACK_ITEM " + std::to_string(duration_) + " " + std::to_string(bonus_damage_);
}

bool AttackBoostItem::Apply(Robot& target) {
    target.ApplyStatus(std::make_unique<AttackBoostStatus>(duration_, bonus_damage_));
    return true;
}

std::unique_ptr<IItem> AttackBoostItem::Clone() const {
    return std::make_unique<AttackBoostItem>(*this);
}