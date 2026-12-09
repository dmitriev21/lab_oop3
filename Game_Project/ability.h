#pragma once
#include <string>
#include <memory>
#include "ability_type.h"

class IGameContext;
class Robot;

class IAbility {
public:
    virtual ~IAbility() = default;

    virtual AbilityType GetType() const = 0;
    virtual std::string GetName() const = 0;
    virtual std::string Serialize() const = 0;
    virtual int GetEnergyCost() const = 0;

    virtual bool Execute(IGameContext& context, Robot& caster, int target_x, int target_y) = 0;
    virtual void Upgrade() = 0;
    virtual std::unique_ptr<IAbility> Clone() const = 0;
};