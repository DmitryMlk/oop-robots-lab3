#include "HealAbility.h"

#include "Robot.h"
#include "ShieldStatus.h"

HealAbility::HealAbility() : healAmount_(InitialHealAmount){}

AbilityKind HealAbility::getKind() const{
	return AbilityKind::Heal;
}

std::string HealAbility::getName() const{
	return "Лечение";
}

std::string HealAbility::getDescription() const{
	return "лечение " + std::to_string(healAmount_) + ", излишек уходит в щит";
}

int HealAbility::getEnergyCost() const{
	return EnergyCost;
}

int HealAbility::getRange() const{
	return 0;
}

int HealAbility::getPower() const{
	return healAmount_;
}

bool HealAbility::requiresTarget() const{
	return false;
}

bool HealAbility::canApply(const Robot& user, const std::optional<Position>&, const AbilityContext&) const{
	return user.isAlive();
}

void HealAbility::apply(Robot& user, const std::optional<Position>&, AbilityContext&){
	int missingHealth = user.getMaxHealth() - user.getHealth();
	user.restoreHealth(healAmount_);
	if(healAmount_ > missingHealth){
		user.addStatus(std::make_unique<ShieldStatus>(healAmount_ - missingHealth));
	}
}

std::optional<AbilityAutoUse> HealAbility::planAutoUse(const Robot& user, const Robot&, const AbilityContext&) const{
	if(user.getHealth() * 2 >= user.getMaxHealth()){
		return std::nullopt;
	}
	return AbilityAutoUse{std::nullopt};
}

void HealAbility::upgrade(){
	healAmount_ += HealUpgrade;
}

int HealAbility::getUpgradeCount() const{
	return (healAmount_ - InitialHealAmount) / HealUpgrade;
}
