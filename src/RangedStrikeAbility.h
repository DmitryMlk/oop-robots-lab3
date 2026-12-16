#ifndef ROBOT_GAME_RANGED_STRIKE_ABILITY_H
#define ROBOT_GAME_RANGED_STRIKE_ABILITY_H

#include "Ability.h"

class RangedStrikeAbility : public Ability{
public:
	RangedStrikeAbility();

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
	static constexpr int EnergyCost = 20;
	static constexpr int Range = 3;
	static constexpr int InitialDamage = 20;
	static constexpr int DamageUpgrade = 10;
	static constexpr int BurningTurns = 3;
	static constexpr int BurningDamage = 5;

	int damage_;
};

#endif
