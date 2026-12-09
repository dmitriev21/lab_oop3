#pragma once
#include <memory>
#include <string>
#include "status_type.h"

class Robot;

class IStatus {
public:
    virtual ~IStatus() = default;

    virtual StatusType GetType() const = 0;
    virtual std::string GetDescription() const = 0;
    virtual std::string Serialize() const = 0;
    virtual std::unique_ptr<IStatus> Clone() const = 0;

    virtual void OnTurnEnd(Robot& target) = 0;
    virtual int ModifyIncomingDamage(int incoming_damage) = 0;

    virtual bool CanMove() const = 0;
    virtual bool CanUseAbility() const = 0;

    virtual bool IsExpired() const = 0;
    virtual void Merge(const IStatus& other) = 0;
};