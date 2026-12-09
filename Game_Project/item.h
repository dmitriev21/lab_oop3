#pragma once
#include <string>
#include <memory>

class Robot;

class IItem {
public:
    virtual ~IItem() = default;

    virtual std::string GetName() const = 0;
    virtual std::string Serialize() const = 0;
    virtual bool Apply(Robot& target) = 0;
    virtual std::unique_ptr<IItem> Clone() const = 0;
};