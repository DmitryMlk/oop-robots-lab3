#include "ControllerEnemy.h"

#include <algorithm>
#include <cstdlib>

ControllerEnemy::ControllerEnemy(RegistryRobot& registry, MovementHandler& movementSystem, AbilityHandler& abilitySystem)
	: registry_(registry), movementSystem_(movementSystem), abilitySystem_(abilitySystem){}

void ControllerEnemy::makeMoves(){
	const Robot* player = registry_.findFirstOfTeam(Team::Player);
	if(player == nullptr){
		return;
	}

	for(Robot* enemy : registry_.getRobotsOfTeam(Team::Enemy)){
		if(!player->isAlive()){
			return;
		}
		useAbilities(*enemy, *player);
		chase(*enemy, *player);
	}
}

void ControllerEnemy::useAbilities(Robot& enemy, const Robot& target){
	for(std::size_t index = 0; index < enemy.getAbilities().getCount(); ++index){
		Ability& ability = enemy.getAbilities().get(index);
		bool isUsed = true;
		while(isUsed && target.isAlive()){
			isUsed = abilitySystem_.useAutomatically(enemy, ability, target);
		}
	}
}

void ControllerEnemy::chase(Robot& enemy, const Robot& target){
	bool hasMoved = true;
	while(hasMoved){
		hasMoved = false;
		for(Direction direction : getDirectionsTowards(enemy.getPosition(), target.getPosition())){
			MoveResult result = movementSystem_.moveRobot(enemy, direction);
			if(result == MoveResult::Moved){
				hasMoved = true;
				break;
			}
			if(result == MoveResult::Attacked || result == MoveResult::Healed){
				return;
			}
		}
	}
}

std::vector<Direction> ControllerEnemy::getDirectionsTowards(const Position& from, const Position& to) const{
	int deltaX = to.getX() - from.getX();
	int deltaY = to.getY() - from.getY();

	std::vector<Direction> directions;
	if(deltaX != 0){
		directions.push_back(deltaX > 0 ? Direction::Right : Direction::Left);
	}
	if(deltaY != 0){
		directions.push_back(deltaY > 0 ? Direction::Down : Direction::Up);
	}
	if(std::abs(deltaY) > std::abs(deltaX)){
		std::reverse(directions.begin(), directions.end());
	}
	return directions;
}
