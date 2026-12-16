#ifndef ROBOT_GAME_ABILITY_BOOK_H
#define ROBOT_GAME_ABILITY_BOOK_H

#include <cstddef>
#include <memory>
#include <vector>

#include "Ability.h"

class AbilityBook{
public:
	void add(std::unique_ptr<Ability> ability);

	std::size_t getCount() const;
	Ability& get(std::size_t index);
	const Ability& get(std::size_t index) const;
	Ability* find(AbilityKind kind) const;
	bool has(AbilityKind kind) const;

private:
	std::vector<std::unique_ptr<Ability>> abilities_;
};

#endif
