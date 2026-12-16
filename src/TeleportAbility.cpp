#include "TeleportAbility.h"

#include <algorithm>

#include "AbilityContext.h"
#include "Robot.h"

TeleportAbility::TeleportAbility() : energyCost_(InitialEnergyCost), upgradeCount_(0){}

AbilityKind TeleportAbility::getKind() const{
	return AbilityKind::Teleport;
}

std::string TeleportAbility::getName() const{
	return "Телепортация";
}

std::string TeleportAbility::getDescription() const{
	return "дальность " + std::to_string(Range);
}

int TeleportAbility::getEnergyCost() const{
	return energyCost_;
}

int TeleportAbility::getRange() const{
	return Range;
}

int TeleportAbility::getPower() const{
	return 0;
}

bool TeleportAbility::requiresTarget() const{
	return true;
}

bool TeleportAbility::canApply(const Robot& user, const std::optional<Position>& target, const AbilityContext& context) const{
	return target && context.getRegistry().canPlaceAt(*target)
		&& user.getPosition().chebyshevDistanceTo(*target) <= Range;
}

void TeleportAbility::apply(Robot& user, const std::optional<Position>& target, AbilityContext& context){
	context.getMovementSystem().relocateRobot(user, *target);
}

std::optional<AbilityAutoUse> TeleportAbility::planAutoUse(const Robot& user, const Robot& opponent, const AbilityContext& context) const{
	Position userPosition = user.getPosition();
	Position opponentPosition = opponent.getPosition();
	int bestDistance = userPosition.manhattanDistanceTo(opponentPosition);
	if(bestDistance < AutoUseMinDistance){
		return std::nullopt;
	}
	std::optional<Position> bestDestination;
	for(int deltaY = -Range; deltaY <= Range; ++deltaY){
		for(int deltaX = -Range; deltaX <= Range; ++deltaX){
			Position candidate(userPosition.getX() + deltaX, userPosition.getY() + deltaY);
			int distance = candidate.manhattanDistanceTo(opponentPosition);
			if(distance < bestDistance && canApply(user, candidate, context)){
				bestDistance = distance;
				bestDestination = candidate;
			}
		}
	}
	if(!bestDestination){
		return std::nullopt;
	}
	return AbilityAutoUse{bestDestination};
}

void TeleportAbility::upgrade(){
	energyCost_ = std::max(MinEnergyCost, energyCost_ - EnergyCostReduction);
	++upgradeCount_;
}

int TeleportAbility::getUpgradeCount() const{
	return upgradeCount_;
}
