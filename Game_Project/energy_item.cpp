#include "energy_item.h"
#include "robot.h"

EnergyItem::EnergyItem(int energy_value)
    : energy_value_(energy_value > 0 ? energy_value : 20) {}

std::string EnergyItem::GetName() const {
    return "Micro Battery (+" + std::to_string(energy_value_) + " EN)";
}

std::string EnergyItem::Serialize() const {
    return "ENERGY_ITEM " + std::to_string(energy_value_);
}

bool EnergyItem::Apply(Robot& target) {
    if (target.current_energy() >= target.max_energy()) return false;
    target.AddEnergy(energy_value_);
    return true;
}

std::unique_ptr<IItem> EnergyItem::Clone() const {
    return std::make_unique<EnergyItem>(*this);
}