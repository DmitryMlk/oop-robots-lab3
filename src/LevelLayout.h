#ifndef ROBOT_GAME_LEVEL_LAYOUT_H
#define ROBOT_GAME_LEVEL_LAYOUT_H

#include <vector>

#include "EnemySpawn.h"
#include "PlayingField.h"
#include "Position.h"

class LevelLayout{
public:
	LevelLayout(PlayingField field, const Position& playerStart, std::vector<EnemySpawn> enemies);

	const PlayingField& getField() const;
	const Position& getPlayerStart() const;
	const std::vector<EnemySpawn>& getEnemies() const;

private:
	void requireFreePassableCell(const Position& position, std::vector<Position>& occupied) const;

	PlayingField field_;
	Position playerStart_;
	std::vector<EnemySpawn> enemies_;
};

#endif
