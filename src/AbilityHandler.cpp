#include "AbilityHandler.h"

AbilityHandler::AbilityHandler(RegistryRobot& registry, MovementHandler& movementSystem, const GameReporter& reporter)
	: context_(registry, movementSystem), reporter_(reporter){}

AbilityResult AbilityHandler::useAbility(Robot& user, Ability& ability, const std::optional<Position>& target){
	if(user.isActionBlocked(RobotAction::UseAbility)){
		return AbilityResult::Overloaded;
	}
	if(!isValidTarget(user, ability, target)){
		return AbilityResult::InvalidTarget;
	}
	if(!user.spendEnergy(ability.getEnergyCost())){
		return AbilityResult::NotEnoughEnergy;
	}
	Position userPosition = user.getPosition();
	ability.apply(user, target, context_);
	reporter_.reportAbilityUse(user, userPosition, ability, target);
	return AbilityResult::Used;
}

bool AbilityHandler::useAutomatically(Robot& user, Ability& ability, const Robot& opponent){
	std::optional<AbilityAutoUse> autoUse = ability.planAutoUse(user, opponent, context_);
	return autoUse && useAbility(user, ability, autoUse->target) == AbilityResult::Used;
}

bool AbilityHandler::isValidTarget(const Robot& user, const Ability& ability, const std::optional<Position>& target) const{
	return ability.canApply(user, target, context_);
}
