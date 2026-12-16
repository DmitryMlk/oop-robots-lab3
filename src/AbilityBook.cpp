#include "AbilityBook.h"

#include <stdexcept>

void AbilityBook::add(std::unique_ptr<Ability> ability){
	if(ability == nullptr){
		throw std::invalid_argument("Нельзя добавить несуществующую способность");
	}
	if(has(ability->getKind())){
		throw std::invalid_argument("Такая способность уже есть у робота");
	}
	abilities_.push_back(std::move(ability));
}

std::size_t AbilityBook::getCount() const{
	return abilities_.size();
}

Ability& AbilityBook::get(std::size_t index){
	return *abilities_.at(index);
}

const Ability& AbilityBook::get(std::size_t index) const{
	return *abilities_.at(index);
}

Ability* AbilityBook::find(AbilityKind kind) const{
	for(const auto& ability : abilities_){
		if(ability->getKind() == kind){
			return ability.get();
		}
	}
	return nullptr;
}

bool AbilityBook::has(AbilityKind kind) const{
	return find(kind) != nullptr;
}
