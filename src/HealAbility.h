#ifndef ROBOT_GAME_HEAL_ABILITY_H
#define ROBOT_GAME_HEAL_ABILITY_H

#include "Ability.h"

class HealAbility : public Ability{
public:
	HealAbility();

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
	static constexpr int EnergyCost = 15;
	static constexpr int InitialHealAmount = 25;
	static constexpr int HealUpgrade = 10;

	int healAmount_;
};

#endif
