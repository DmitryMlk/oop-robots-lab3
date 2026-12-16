#ifndef ROBOT_GAME_TELEPORT_ABILITY_H
#define ROBOT_GAME_TELEPORT_ABILITY_H

#include "Ability.h"

class TeleportAbility : public Ability{
public:
	TeleportAbility();

	AbilityKind getKind() const override;
	std::string getName() const override;
	std::string getDescription() const override;
	int getEnergyCost() const override;
	int getRange() const override;
	int getPower() const override;
	bool requiresTarget() const override;

	bool canApply(const Robot& user, const std::optional<Position>& target, const AbilityContext& context) const override;
	void apply(Robot& user, const std::optional<Position>& target, AbilityContext& context) override;
	std::optional<AbilityAutoUse> planAutoUse(const Robot& user, const Robot& opponent, const AbilityContext& context) const override;
	void upgrade() override;
	int getUpgradeCount() const override;

private:
	static constexpr int Range = 5;
	static constexpr int AutoUseMinDistance = 4;
	static constexpr int InitialEnergyCost = 25;
	static constexpr int EnergyCostReduction = 5;
	static constexpr int MinEnergyCost = 5;

	int energyCost_;
	int upgradeCount_;
};

#endif
