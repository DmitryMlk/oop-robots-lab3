#ifndef ROBOT_GAME_ROBOT_FACTORY_H
#define ROBOT_GAME_ROBOT_FACTORY_H

#include <array>
#include <cstddef>
#include <memory>
#include <random>
#include <vector>

#include "AbilityFactory.h"
#include "AbilityRecord.h"
#include "ItemFactory.h"
#include "Robot.h"
#include "RobotParams.h"
#include "RobotState.h"
#include "StatusFactory.h"
#include "StatusRecord.h"

class RobotFactory{
public:
	RobotFactory();

	std::unique_ptr<Robot> createPlayer() const;
	std::unique_ptr<Robot> createEnemy(int rank, int strengthPercent);
	std::unique_ptr<Robot> restore(const RobotState& state) const;

private:
	RobotParams scaleEnemyCharacteristics(int strengthPercent) const;
	void restoreAbilities(Robot& robot, const std::vector<AbilityRecord>& abilities) const;
	void restoreStatuses(Robot& robot, const std::vector<StatusRecord>& statuses) const;
	void restoreInventory(Robot& robot, const RobotState& state) const;

	static constexpr RobotParams PlayerCharacteristics{100, 25, 60, 80, 4};
	static constexpr RobotParams EnemyCharacteristics{60, 10, 40, 100, 2};
	static constexpr std::size_t InventoryCapacity = 5;
	static constexpr std::size_t MaxInventoryCapacity = 20;
	static constexpr int MaxAbilityUpgrades = 20;
	static constexpr int MaxEnemyRank = 20;
	static constexpr int MinStrengthPercent = 10;
	static constexpr int MaxStrengthPercent = 500;
	static constexpr int PercentBase = 100;
	static constexpr std::array<AbilityKind, 2> EnemyAbilities{AbilityKind::Heal, AbilityKind::Teleport};

	AbilityFactory abilityFactory_;
	StatusFactory statusFactory_;
	ItemFactory itemFactory_;
	std::mt19937 randomEngine_;
};

#endif
