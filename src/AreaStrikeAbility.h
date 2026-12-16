#ifndef ROBOT_GAME_AREA_STRIKE_ABILITY_H
#define ROBOT_GAME_AREA_STRIKE_ABILITY_H

#include <vector>

#include "Ability.h"

class AreaStrikeAbility : public Ability{
public:
	AreaStrikeAbility();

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
	std::vector<Robot*> findTargets(const Robot& user, const AbilityContext& context) const;

	static constexpr int EnergyCost = 15;
	static constexpr int InitialRadius = 1;

	int radius_;
};

#endif
