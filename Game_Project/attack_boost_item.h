#pragma once
#include "item.h"

class AttackBoostItem : public IItem {
public:
    AttackBoostItem(int duration = 3, int bonus_damage = 15);

    std::string GetName() const override;
    std::string Serialize() const override;
    bool Apply(Robot& target) override;
    std::unique_ptr<IItem> Clone() const override;

private:
    int duration_;
    int bonus_damage_;
};