#include "GameReporter.h"

#include "AbilityHandler.h"
#include "MovementHandler.h"
#include "Team.h"

GameReporter::GameReporter(const EventBus& eventBus) : eventBus_(eventBus){}

void GameReporter::reportProgramInfo(const std::string& message) const{
	publish(LogLevel::ProgramInfo, message);
}

void GameReporter::reportProgramError(const std::string& message) const{
	publish(LogLevel::ProgramError, message);
}

void GameReporter::reportGameInfo(const std::string& message) const{
	publish(LogLevel::GameInfo, message);
}

void GameReporter::reportGameError(const std::string& message) const{
	publish(LogLevel::GameError, message);
}

void GameReporter::reportMove(const Robot& robot, const Position& from, const Position& to) const{
	reportGameInfo(describeRobot(robot, from) + " переместился на клетку " + describePosition(to));
}

void GameReporter::reportInteraction(const Robot& robot, const Position& position, const Robot& target, const Position& targetPosition) const{
	std::string actor = describeRobot(robot, position);
	std::string targetName = describeRobot(target, targetPosition);
	if(!robot.isEnemyOf(target)){
		reportGameInfo("Лечение: " + actor + " -> " + targetName);
		return;
	}
	std::string message = "Атака: " + actor + " -> " + targetName + ", здоровье цели "
		+ std::to_string(target.getHealth()) + "/" + std::to_string(target.getMaxHealth());
	if(!target.isAlive()){
		message += ", цель уничтожена";
	}
	reportGameInfo(message);
}

void GameReporter::reportAbilityUse(const Robot& user, const Position& userPosition, const Ability& ability, const std::optional<Position>& target) const{
	std::string message = describeRobot(user, userPosition) + " применил способность «"
		+ ability.getName() + "»";
	if(target){
		message += " на клетку " + describePosition(*target);
	}
	reportGameInfo(message + ", энергия " + std::to_string(user.getEnergy()) + "/" + std::to_string(user.getMaxEnergy()));
}

void GameReporter::reportStatusApplied(const Robot& robot, const Status& status, const std::string& source) const{
	std::string owner = robot.getTeam() == Team::Player ? "Игрок" : "Враг";
	reportGameInfo(owner + " получил статус «" + status.getName() + "» (" + source + ")");
}

void GameReporter::reportRewardChosen(const RankReward& reward) const{
	std::string action = reward.isUpgrade ? "улучшил способность «" : "получил способность «";
	reportGameInfo("Игрок " + action + reward.abilityName + "»");
}

void GameReporter::reportMoveFailure(MoveResult result) const{
	switch(result){
		case MoveResult::OutOfBounds:
			reportGameError("Попытка выйти за границу поля");
			break;
		case MoveResult::ImpassableCell:
			reportGameError("Попытка переместиться на непроходимую клетку");
			break;
		case MoveResult::NotEnoughMovementPoints:
			reportGameError("Не хватает очков хода, чтобы пройти на эту клетку");
			break;
		case MoveResult::Slowed:
			reportGameError("Робот замедлен и не может двигаться в этот ход");
			break;
		case MoveResult::InteractionFailed:
			reportGameError("Не хватает энергии для взаимодействия с роботом");
			break;
		case MoveResult::Moved:
		case MoveResult::Attacked:
		case MoveResult::Healed:
			break;
	}
}

void GameReporter::reportAbilityFailure(AbilityResult result) const{
	switch(result){
		case AbilityResult::Overloaded:
			reportGameError("Перегрузка: способность не сработала, перегрузка снята");
			break;
		case AbilityResult::InvalidTarget:
			reportGameError("Нелегитимная цель для способности");
			break;
		case AbilityResult::NotEnoughEnergy:
			reportGameError("Не хватает энергии для способности");
			break;
		case AbilityResult::Used:
			break;
	}
}

void GameReporter::publish(LogLevel level, const std::string& message) const{
	eventBus_.publish(GameEvent(level, message));
}

std::string GameReporter::describeRobot(const Robot& robot, const Position& position) const{
	std::string name = robot.getTeam() == Team::Player ? "Игрок" : "Враг ранга " + std::to_string(robot.getRank());
	return name + " " + describePosition(position);
}

std::string GameReporter::describePosition(const Position& position) const{
	return "(" + std::to_string(position.getX()) + ", " + std::to_string(position.getY()) + ")";
}
