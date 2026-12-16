#include "DifficultySettings.h"

#include <algorithm>
#include <stdexcept>
#include <utility>

DifficultySettings::DifficultySettings(Difficulty difficulty, std::vector<GameModifier> modifiers)
	: difficulty_(difficulty), modifiers_(std::move(modifiers)){
	for(auto iterator = modifiers_.begin(); iterator != modifiers_.end(); ++iterator){
		if(std::find(std::next(iterator), modifiers_.end(), *iterator) != modifiers_.end()){
			throw std::invalid_argument("Модификатор сложности не может повторяться");
		}
	}
}

DifficultySettings::DifficultySettings(Difficulty difficulty, std::mt19937& randomEngine)
	: DifficultySettings(difficulty, chooseModifiers(difficulty, randomEngine)){}

Difficulty DifficultySettings::getDifficulty() const{
	return difficulty_;
}

const std::vector<GameModifier>& DifficultySettings::getModifiers() const{
	return modifiers_;
}

bool DifficultySettings::hasModifier(GameModifier modifier) const{
	return std::find(modifiers_.begin(), modifiers_.end(), modifier) != modifiers_.end();
}

int DifficultySettings::getEnemyStrengthPercent() const{
	switch(difficulty_){
		case Difficulty::Easy: return 70;
		case Difficulty::Normal: return 100;
		case Difficulty::Hard: return 130;
		case Difficulty::Nightmare: return 160;
	}
	return 100;
}

bool DifficultySettings::canUseAbility(int abilityUsesThisTurn) const{
	return !hasModifier(GameModifier::SingleAbilityPerTurn) || abilityUsesThisTurn < LimitedAbilityUsesPerTurn;
}

bool DifficultySettings::appliesRandomStatusEachTurn() const{
	return hasModifier(GameModifier::RandomStatusEachTurn);
}

bool DifficultySettings::keepsStatusesBetweenLevels() const{
	return hasModifier(GameModifier::StatusesPersistBetweenLevels);
}

bool DifficultySettings::allowsAbilityUpgrades() const{
	return !hasModifier(GameModifier::NoAbilityUpgrades);
}

std::vector<GameModifier> DifficultySettings::chooseModifiers(Difficulty difficulty, std::mt19937& randomEngine) const{
	std::vector<GameModifier> modifiers(AllModifiers.begin(), AllModifiers.end());
	std::shuffle(modifiers.begin(), modifiers.end(), randomEngine);
	modifiers.resize(static_cast<std::size_t>(getModifierCount(difficulty)));
	return modifiers;
}

int DifficultySettings::getModifierCount(Difficulty difficulty) const{
	switch(difficulty){
		case Difficulty::Easy: return 0;
		case Difficulty::Normal: return 1;
		case Difficulty::Hard: return 2;
		case Difficulty::Nightmare: return 3;
	}
	return 0;
}
