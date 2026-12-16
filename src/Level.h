#ifndef ROBOT_GAME_LEVEL_H
#define ROBOT_GAME_LEVEL_H

#include "AbilityHandler.h"
#include "CellStatusTrigger.h"
#include "ControllerEnemy.h"
#include "GameReporter.h"
#include "MovementHandler.h"
#include "PlayingField.h"
#include "Position.h"
#include "RegistryRobot.h"
#include "Robot.h"

class Level{
public:
	Level(int number, PlayingField field, const Position& playerStart, const GameReporter& reporter);
	Level(const Level&) = delete;
	Level& operator=(const Level&) = delete;

	int getNumber() const;
	const Position& getPlayerStart() const;
	const PlayingField& getField() const;
	const RegistryRobot& getRegistry() const;
	RegistryRobot& getRegistry();
	MovementHandler& getMovementHandler();
	AbilityHandler& getAbilityHandler();
	ControllerEnemy& getEnemyController();

	Robot* findPlayer() const;
	bool isCleared() const;

private:
	int number_;
	PlayingField field_;
	Position playerStart_;
	RegistryRobot registry_;
	CellStatusTrigger cellStatusTrigger_;
	MovementHandler movementHandler_;
	AbilityHandler abilityHandler_;
	ControllerEnemy enemyController_;
};

#endif
