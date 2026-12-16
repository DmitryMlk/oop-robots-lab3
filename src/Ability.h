#ifndef ROBOT_GAME_ABILITY_H
#define ROBOT_GAME_ABILITY_H

#include <optional>
#include <string>

#include "AbilityAutoUse.h"
#include "AbilityKind.h"
#include "Position.h"

class AbilityContext;
class Robot;

class Ability{
public:
	virtual ~Ability() = default;

	virtual AbilityKind getKind() const = 0;
	virtual std::string getName() const = 0;
	virtual std::string getDescription() const = 0;
	virtual int getEnergyCost() const = 0;
	virtual int getRange() const = 0;
	virtual int getPower() const = 0;
	virtual bool requiresTarget() const = 0;

	virtual bool canApply(const Robot& user, const std::optional<Position>& target, const AbilityContext& context) const = 0;
	virtual void apply(Robot& user, const std::optional<Position>& target, AbilityContext& context) = 0;
	virtual std::optional<AbilityAutoUse> planAutoUse(const Robot& user, const Robot& opponent, const AbilityContext& context) const = 0;
	virtual void upgrade() = 0;
	virtual int getUpgradeCount() const = 0;
};

#endif
