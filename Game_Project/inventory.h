#pragma once
#include <vector>
#include <memory>
#include "item.h"

class Robot;

class Inventory {
public:
    Inventory() = default;

    Inventory(const Inventory& other);
    Inventory& operator=(const Inventory& other);
    Inventory(Inventory&& other) noexcept = default;
    Inventory& operator=(Inventory&& other) noexcept = default;
    ~Inventory() = default;

    bool AddItem(std::unique_ptr<IItem> item);
    bool UseItem(size_t index, Robot& target);
    void Clear();
    size_t size() const;
    const std::vector<std::unique_ptr<IItem>>& items() const;

private:
    std::vector<std::unique_ptr<IItem>> items_;
    static constexpr size_t kMaxCapacity = 6;
};