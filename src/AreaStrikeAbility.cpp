#include "AreaStrikeAbility.h"

#include "AbilityContext.h"
#include "OverloadStatus.h"
#include "Robot.h"

AreaStrikeAbility::AreaStrikeAbility() : radius_(InitialRadius){}

AbilityKind AreaStrikeAbility::getKind() const{
	return AbilityKind::AreaStrike;
}

std::string AreaStrikeAbility::getName() const{
	return "Удар вокруг";
}

std::string AreaStrikeAbility::getDescription() const{
	return "радиус " + std::to_string(radius_) + ", урон равен атаке, накладывает перегрузку";
}

int AreaStrikeAbility::getEnergyCost() const{
	return EnergyCost;
}

int AreaStrikeAbility::getRange() const{
	return radius_;
}

int AreaStrikeAbility::getPower() const{
	return 0;
}

bool AreaStrikeAbility::requiresTarget() const{
	return false;
}

bool AreaStrikeAbility::canApply(const Robot& user, const std::optional<Position>&, const AbilityContext& context) const{
	return !findTargets(user, context).empty();
}

void AreaStrikeAbility::apply(Robot& user, const std::optional<Position>&, AbilityContext& context){
	for(Robot* target : findTargets(user, context)){
		user.dealDamage(*target, user.getAttackPower());
		if(target->isAlive()){
			target->addStatus(std::make_unique<OverloadStatus>());
		}
	}
}

std::optional<AbilityAutoUse> AreaStrikeAbility::planAutoUse(const Robot& user, const Robot& opponent, const AbilityContext&) const{
	if(!opponent.isAlive() || user.getPosition().chebyshevDistanceTo(opponent.getPosition()) > radius_){
		return std::nullopt;
	}
	return AbilityAutoUse{std::nullopt};
}

void AreaStrikeAbility::upgrade(){
	++radius_;
}

std::vector<Robot*> AreaStrikeAbility::findTargets(const Robot& user, const AbilityContext& context) const{
	std::vector<Robot*> targets;
	for(Robot* robot : context.getRegistry().getAllRobots()){
		if(robot != &user && robot->isAlive() && user.getPosition().chebyshevDistanceTo(robot->getPosition()) <= radius_){
			targets.push_back(robot);
		}
	}
	return targets;
}

int AreaStrikeAbility::getUpgradeCount() const{
	return radius_ - InitialRadius;
}
