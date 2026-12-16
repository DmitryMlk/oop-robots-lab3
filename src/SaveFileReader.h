#ifndef ROBOT_GAME_SAVE_FILE_READER_H
#define ROBOT_GAME_SAVE_FILE_READER_H

#include <string>
#include <vector>

#include "AbilityRecord.h"
#include "DifficultySettings.h"
#include "FieldCell.h"
#include "GameSnapshot.h"
#include "PlacedRobotState.h"
#include "PlayingField.h"
#include "RobotState.h"
#include "RobotStats.h"
#include "SaveTokenReader.h"
#include "StatusFactory.h"
#include "StatusRecord.h"

class SaveFileReader{
public:
	GameSnapshot read(const std::string& text) const;

private:
	DifficultySettings readDifficulty(SaveTokenReader& reader) const;
	PlayingField readField(SaveTokenReader& reader) const;
	FieldCell readCell(SaveTokenReader& reader) const;
	PlacedRobotState readRobot(SaveTokenReader& reader, const PlayingField& field) const;
	RobotStats readStats(SaveTokenReader& reader) const;
	std::vector<AbilityRecord> readAbilities(SaveTokenReader& reader) const;
	std::vector<StatusRecord> readStatuses(SaveTokenReader& reader) const;
	StatusRecord readStatus(SaveTokenReader& reader) const;
	void readInventory(SaveTokenReader& reader, RobotState& state) const;

	static constexpr int MaxLevelNumber = 1000000;
	static constexpr int MaxTurnNumber = 1000000;
	static constexpr int MaxAbilityUsesPerTurn = 1000;
	static constexpr int MaxStatValue = 1000000;
	static constexpr int MaxStatusValue = 10000;
	static constexpr int MaxModifierCount = 4;
	static constexpr int MaxAbilityCount = 4;
	static constexpr int MaxStatusCount = 6;
	static constexpr int MaxAbilityUpgrades = 20;
	static constexpr int MaxInventoryCapacity = 20;
	static constexpr int LastModeValue = 2;
	static constexpr int LastDifficultyValue = 3;
	static constexpr int LastModifierValue = 3;
	static constexpr int LastTeamValue = 1;
	static constexpr int LastAbilityKindValue = 3;
	static constexpr int LastStatusKindValue = 5;
	static constexpr int LastItemKindValue = 2;

	StatusFactory statusFactory_;
};

#endif
