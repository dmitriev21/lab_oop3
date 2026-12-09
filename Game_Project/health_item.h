#pragma once
#include "item.h"

class HealthItem : public IItem {
public:
    explicit HealthItem(int heal_value = 40);

    std::string GetName() const override;
    std::string Serialize() const override;
    bool Apply(Robot& target) override;
    std::unique_ptr<IItem> Clone() const override;

private:
    int heal_value_;
};