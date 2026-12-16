#ifndef ROBOT_GAME_DIFFICULTY_SETTINGS_H
#define ROBOT_GAME_DIFFICULTY_SETTINGS_H

#include <array>
#include <random>
#include <vector>

enum class GameModifier{
	SingleAbilityPerTurn,
	RandomStatusEachTurn,
	StatusesPersistBetweenLevels,
	NoAbilityUpgrades
};

enum class Difficulty{
	Easy,
	Normal,
	Hard,
	Nightmare
};

class DifficultySettings{
public:
	DifficultySettings(Difficulty difficulty, std::vector<GameModifier> modifiers);
	DifficultySettings(Difficulty difficulty, std::mt19937& randomEngine);

	Difficulty getDifficulty() const;
	const std::vector<GameModifier>& getModifiers() const;
	bool hasModifier(GameModifier modifier) const;
	int getEnemyStrengthPercent() const;

	bool canUseAbility(int abilityUsesThisTurn) const;
	bool appliesRandomStatusEachTurn() const;
	bool keepsStatusesBetweenLevels() const;
	bool allowsAbilityUpgrades() const;

private:
	std::vector<GameModifier> chooseModifiers(Difficulty difficulty, std::mt19937& randomEngine) const;
	int getModifierCount(Difficulty difficulty) const;

	static constexpr std::array<GameModifier, 4> AllModifiers{
		GameModifier::SingleAbilityPerTurn, GameModifier::RandomStatusEachTurn,
		GameModifier::StatusesPersistBetweenLevels, GameModifier::NoAbilityUpgrades};
	static constexpr int LimitedAbilityUsesPerTurn = 1;

	Difficulty difficulty_;
	std::vector<GameModifier> modifiers_;
};

#endif
