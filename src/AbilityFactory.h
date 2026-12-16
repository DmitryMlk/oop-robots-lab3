#ifndef ROBOT_GAME_ABILITY_FACTORY_H
#define ROBOT_GAME_ABILITY_FACTORY_H

#include <array>
#include <memory>

#include "Ability.h"

class AbilityFactory{
public:
	std::unique_ptr<Ability> create(AbilityKind kind) const;
	const std::array<AbilityKind, 4>& getAllKinds() const;

private:
	static constexpr std::array<AbilityKind, 4> AllKinds{
		AbilityKind::AreaStrike, AbilityKind::RangedStrike, AbilityKind::Heal, AbilityKind::Teleport};
};

#endif
