#pragma once
#include "item.h"

class EnergyItem : public IItem {
public:
    explicit EnergyItem(int energy_value = 40);

    std::string GetName() const override;
    std::string Serialize() const override;
    bool Apply(Robot& target) override;
    std::unique_ptr<IItem> Clone() const override;

private:
    int energy_value_;
};