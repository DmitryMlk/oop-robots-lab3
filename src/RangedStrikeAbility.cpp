#include "RangedStrikeAbility.h"

#include "AbilityContext.h"
#include "BurningStatus.h"
#include "Robot.h"

RangedStrikeAbility::RangedStrikeAbility() : damage_(InitialDamage){}

AbilityKind RangedStrikeAbility::getKind() const{
	return AbilityKind::RangedStrike;
}

std::string RangedStrikeAbility::getName() const{
	return "Дальний удар";
}

std::string RangedStrikeAbility::getDescription() const{
	return "дальность " + std::to_string(Range) + ", урон " + std::to_string(damage_) + ", поджигает";
}

int RangedStrikeAbility::getEnergyCost() const{
	return EnergyCost;
}

int RangedStrikeAbility::getRange() const{
	return Range;
}

int RangedStrikeAbility::getPower() const{
	return damage_;
}

bool RangedStrikeAbility::requiresTarget() const{
	return true;
}

bool RangedStrikeAbility::canApply(const Robot& user, const std::optional<Position>& target, const AbilityContext& context) const{
	if(!target){
		return false;
	}
	const Robot* targetRobot = context.getRegistry().findRobotAt(*target);
	return targetRobot != nullptr && targetRobot != &user && targetRobot->isAlive()
		&& user.getPosition().chebyshevDistanceTo(*target) <= Range;
}

void RangedStrikeAbility::apply(Robot& user, const std::optional<Position>& target, AbilityContext& context){
	Robot* targetRobot = context.getRegistry().findRobotAt(*target);
	user.dealDamage(*targetRobot, damage_);
	if(targetRobot->isAlive()){
		targetRobot->addStatus(std::make_unique<BurningStatus>(BurningTurns, BurningDamage));
	}
}

std::optional<AbilityAutoUse> RangedStrikeAbility::planAutoUse(const Robot& user, const Robot& opponent, const AbilityContext& context) const{
	if(!canApply(user, opponent.getPosition(), context)){
		return std::nullopt;
	}
	return AbilityAutoUse{opponent.getPosition()};
}

void RangedStrikeAbility::upgrade(){
	damage_ += DamageUpgrade;
}

int RangedStrikeAbility::getUpgradeCount() const{
	return (damage_ - InitialDamage) / DamageUpgrade;
}
