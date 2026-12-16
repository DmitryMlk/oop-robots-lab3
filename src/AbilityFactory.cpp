#include "AbilityFactory.h"

#include <stdexcept>

#include "AreaStrikeAbility.h"
#include "HealAbility.h"
#include "RangedStrikeAbility.h"
#include "TeleportAbility.h"

std::unique_ptr<Ability> AbilityFactory::create(AbilityKind kind) const{
	switch(kind){
		case AbilityKind::AreaStrike:
			return std::make_unique<AreaStrikeAbility>();
		case AbilityKind::RangedStrike:
			return std::make_unique<RangedStrikeAbility>();
		case AbilityKind::Heal:
			return std::make_unique<HealAbility>();
		case AbilityKind::Teleport:
			return std::make_unique<TeleportAbility>();
	}
	throw std::invalid_argument("Неизвестный вид способности");
}

const std::array<AbilityKind, 4>& AbilityFactory::getAllKinds() const{
	return AllKinds;
}
