#include "inventory.h"
#include "robot.h"

Inventory::Inventory(const Inventory& other) {
    for (const auto& item : other.items_) {
        if (item) items_.push_back(item->Clone());
    }
}

Inventory& Inventory::operator=(const Inventory& other) {
    if (this == &other) return *this;
    items_.clear();
    for (const auto& item : other.items_) {
        if (item) items_.push_back(item->Clone());
    }
    return *this;
}

bool Inventory::AddItem(std::unique_ptr<IItem> item) {
    if (!item || items_.size() >= kMaxCapacity) return false;
    items_.push_back(std::move(item));
    return true;
}

bool Inventory::UseItem(size_t index, Robot& target) {
    if (index >= items_.size() || !items_[index]) return false;
    if (items_[index]->Apply(target)) {
        items_.erase(items_.begin() + static_cast<long>(index));
        return true;
    }
    return false;
}

void Inventory::Clear() {
    items_.clear();
}

size_t Inventory::size() const { return items_.size(); }
const std::vector<std::unique_ptr<IItem>>& Inventory::items() const { return items_; }