#include "Level.h"

#include <stdexcept>
#include <utility>

#include "Team.h"

Level::Level(int number, PlayingField field, const Position& playerStart, const GameReporter& reporter)
	: number_(number),
	field_(std::move(field)),
	playerStart_(playerStart),
	registry_(field_),
	cellStatusTrigger_(field_, reporter),
	movementHandler_(field_, registry_, cellStatusTrigger_, reporter),
	abilityHandler_(registry_, movementHandler_, reporter),
	enemyController_(registry_, movementHandler_, abilityHandler_){
	if(number_ < 1){
		throw std::invalid_argument("Номер уровня должен быть положительным");
	}
	if(!field_.contains(playerStart_) || !field_.getCell(playerStart_).isPassable()){
		throw std::invalid_argument("Стартовая клетка игрока должна быть проходимой клеткой поля");
	}
}

int Level::getNumber() const{
	return number_;
}

const Position& Level::getPlayerStart() const{
	return playerStart_;
}

const PlayingField& Level::getField() const{
	return field_;
}

const RegistryRobot& Level::getRegistry() const{
	return registry_;
}

RegistryRobot& Level::getRegistry(){
	return registry_;
}

MovementHandler& Level::getMovementHandler(){
	return movementHandler_;
}

AbilityHandler& Level::getAbilityHandler(){
	return abilityHandler_;
}

ControllerEnemy& Level::getEnemyController(){
	return enemyController_;
}

Robot* Level::findPlayer() const{
	return registry_.findFirstOfTeam(Team::Player);
}

bool Level::isCleared() const{
	return !registry_.hasRobotsOfTeam(Team::Enemy);
}
