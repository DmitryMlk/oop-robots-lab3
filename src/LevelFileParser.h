#ifndef ROBOT_GAME_LEVEL_FILE_PARSER_H
#define ROBOT_GAME_LEVEL_FILE_PARSER_H

#include <optional>
#include <string>
#include <vector>

#include "EnemySpawn.h"
#include "FieldCell.h"
#include "GeneratorStatus.h"
#include "LevelLayout.h"
#include "PlayingField.h"
#include "Position.h"
#include "StatusKind.h"

class LevelFileParser{
public:
	std::vector<LevelLayout> parse(const std::string& path);

private:
	int readEnemyRank(const std::string& header, int lineNumber) const;
	LevelLayout buildLayout(const std::vector<std::string>& rows, int enemyRank, int firstLineNumber);
	PlayingField createField(int width, int height, int lineNumber) const;
	FieldCell createCell(char symbol, int lineNumber);
	std::optional<StatusKind> findCellStatus(char symbol) const;
	std::string describeLine(int lineNumber) const;

	static constexpr char WallSymbol = '#';
	static constexpr char PlainSymbol = '.';
	static constexpr char RoughSymbol = '~';
	static constexpr char MountainSymbol = '^';
	static constexpr char PlayerSymbol = '@';
	static constexpr char EnemySymbol = 'E';
	static constexpr char CommentSymbol = ';';
	static constexpr int RoughMovementCost = 2;

	GeneratorStatus statusGenerator_;
};

#endif
