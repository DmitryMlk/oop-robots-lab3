#include "SaveFileReader.h"

#include <stdexcept>

#include "SaveFormat.h"

GameSnapshot SaveFileReader::read(const std::string& text) const{
	SaveTokenReader reader(text);
	reader.expectKeyword(SaveFormat::Signature);
	reader.readInt(SaveFormat::Version, SaveFormat::Version, "версия формата");

	reader.expectKeyword("MODE");
	auto mode = static_cast<GameMode>(reader.readInt(0, LastModeValue, "режим игры"));
	DifficultySettings difficulty = readDifficulty(reader);
	reader.expectKeyword("LEVEL");
	int levelNumber = reader.readInt(1, MaxLevelNumber, "номер уровня");
	reader.expectKeyword("TURN");
	int turnNumber = reader.readInt(1, MaxTurnNumber, "номер хода");
	int abilityUses = reader.readInt(0, MaxAbilityUsesPerTurn, "применения способностей за ход");
	PlayingField field = readField(reader);

	reader.expectKeyword("ROBOTS");
	int robotCount = reader.readInt(1, field.getWidth() * field.getHeight(), "количество роботов");
	std::vector<PlacedRobotState> robots;
	for(int index = 0; index < robotCount; ++index){
		robots.push_back(readRobot(reader, field));
	}
	reader.expectKeyword("END");
	reader.expectEnd();
	return GameSnapshot{mode, difficulty, levelNumber, TurnState(turnNumber, abilityUses), field, robots};
}

DifficultySettings SaveFileReader::readDifficulty(SaveTokenReader& reader) const{
	reader.expectKeyword("DIFFICULTY");
	auto difficulty = static_cast<Difficulty>(reader.readInt(0, LastDifficultyValue, "сложность"));
	reader.expectKeyword("MODIFIERS");
	int modifierCount = reader.readInt(0, MaxModifierCount, "количество модификаторов");
	std::vector<GameModifier> modifiers;
	for(int index = 0; index < modifierCount; ++index){
		modifiers.push_back(static_cast<GameModifier>(reader.readInt(0, LastModifierValue, "модификатор")));
	}
	return DifficultySettings(difficulty, modifiers);
}

PlayingField SaveFileReader::readField(SaveTokenReader& reader) const{
	reader.expectKeyword("FIELD");
	int width = reader.readInt(PlayingField::MinSize, PlayingField::MaxSize, "ширина поля");
	int height = reader.readInt(PlayingField::MinSize, PlayingField::MaxSize, "высота поля");
	PlayingField field(width, height);
	for(int y = 0; y < height; ++y){
		for(int x = 0; x < width; ++x){
			field.setCell(Position(x, y), readCell(reader));
		}
	}
	return field;
}

FieldCell SaveFileReader::readCell(SaveTokenReader& reader) const{
	reader.expectKeyword("CELL");
	bool passable = reader.readInt(0, 1, "проходимость клетки") == 1;
	int movementCost = reader.readInt(FieldCell::MinMovementCost, FieldCell::MaxMovementCost, "стоимость клетки");
	int statusCount = reader.readInt(0, static_cast<int>(FieldCell::MaxStatusCount), "количество статусов клетки");
	FieldCell cell(passable, movementCost);
	for(int index = 0; index < statusCount; ++index){
		cell.addStatus(statusFactory_.create(readStatus(reader)));
	}
	return cell;
}

PlacedRobotState SaveFileReader::readRobot(SaveTokenReader& reader, const PlayingField& field) const{
	reader.expectKeyword("ROBOT");
	int x = reader.readInt(0, field.getWidth() - 1, "координата x робота");
	int y = reader.readInt(0, field.getHeight() - 1, "координата y робота");
	auto team = static_cast<Team>(reader.readInt(0, LastTeamValue, "команда робота"));
	RobotState state{team, readStats(reader), readAbilities(reader), readStatuses(reader), 0, {}};
	readInventory(reader, state);
	return PlacedRobotState{Position(x, y), state};
}

RobotStats SaveFileReader::readStats(SaveTokenReader& reader) const{
	RobotStats stats{};
	stats.health = reader.readInt(0, MaxStatValue, "здоровье");
	stats.maxHealth = reader.readInt(1, MaxStatValue, "максимальное здоровье");
	stats.energy = reader.readInt(0, MaxStatValue, "энергия");
	stats.maxEnergy = reader.readInt(1, MaxStatValue, "максимальная энергия");
	stats.movementPoints = reader.readInt(0, MaxStatValue, "очки хода");
	stats.speed = reader.readInt(1, MaxStatValue, "скорость");
	stats.attackPower = reader.readInt(1, MaxStatValue, "атака");
	stats.experience = reader.readInt(0, MaxStatValue, "опыт");
	stats.experienceForNextRank = reader.readInt(1, MaxStatValue, "опыт до ранга");
	stats.rank = reader.readInt(1, MaxStatValue, "ранг");
	stats.pendingRankRewards = reader.readInt(0, MaxStatValue, "награды за ранг");
	return stats;
}

std::vector<AbilityRecord> SaveFileReader::readAbilities(SaveTokenReader& reader) const{
	reader.expectKeyword("ABILITIES");
	int count = reader.readInt(0, MaxAbilityCount, "количество способностей");
	std::vector<AbilityRecord> abilities;
	for(int index = 0; index < count; ++index){
		auto kind = static_cast<AbilityKind>(reader.readInt(0, LastAbilityKindValue, "способность"));
		int upgradeCount = reader.readInt(0, MaxAbilityUpgrades, "улучшения способности");
		abilities.push_back(AbilityRecord{kind, upgradeCount});
	}
	return abilities;
}

std::vector<StatusRecord> SaveFileReader::readStatuses(SaveTokenReader& reader) const{
	reader.expectKeyword("STATUSES");
	int count = reader.readInt(0, MaxStatusCount, "количество статусов");
	std::vector<StatusRecord> statuses;
	for(int index = 0; index < count; ++index){
		statuses.push_back(readStatus(reader));
	}
	return statuses;
}

StatusRecord SaveFileReader::readStatus(SaveTokenReader& reader) const{
	auto kind = static_cast<StatusKind>(reader.readInt(0, LastStatusKindValue, "вид статуса"));
	int strength = reader.readInt(1, MaxStatusValue, "сила статуса");
	int parameter = reader.readInt(0, MaxStatusValue, "параметр статуса");
	return StatusRecord{kind, strength, parameter};
}

void SaveFileReader::readInventory(SaveTokenReader& reader, RobotState& state) const{
	reader.expectKeyword("INVENTORY");
	state.inventoryCapacity = static_cast<std::size_t>(reader.readInt(0, MaxInventoryCapacity, "вместимость инвентаря"));
	int itemCount = reader.readInt(0, static_cast<int>(state.inventoryCapacity), "количество предметов");
	for(int index = 0; index < itemCount; ++index){
		state.items.push_back(static_cast<ItemKind>(reader.readInt(0, LastItemKindValue, "предмет")));
	}
}
