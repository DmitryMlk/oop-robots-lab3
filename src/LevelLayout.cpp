#include "LevelLayout.h"

#include <algorithm>
#include <stdexcept>
#include <utility>

LevelLayout::LevelLayout(PlayingField field, const Position& playerStart, std::vector<EnemySpawn> enemies)
	: field_(std::move(field)), playerStart_(playerStart), enemies_(std::move(enemies)){
	if(enemies_.empty()){
		throw std::invalid_argument("На уровне должен быть хотя бы один враг");
	}
	std::vector<Position> occupied;
	requireFreePassableCell(playerStart_, occupied);
	for(const EnemySpawn& enemy : enemies_){
		if(enemy.rank < 1){
			throw std::invalid_argument("Ранг врага должен быть положительным");
		}
		requireFreePassableCell(enemy.position, occupied);
	}
}

const PlayingField& LevelLayout::getField() const{
	return field_;
}

const Position& LevelLayout::getPlayerStart() const{
	return playerStart_;
}

const std::vector<EnemySpawn>& LevelLayout::getEnemies() const{
	return enemies_;
}

void LevelLayout::requireFreePassableCell(const Position& position, std::vector<Position>& occupied) const{
	if(!field_.contains(position) || !field_.getCell(position).isPassable()){
		throw std::invalid_argument("Робот должен стоять на проходимой клетке поля");
	}
	auto isSamePosition = [&position](const Position& other){
		return !(position < other) && !(other < position);
	};
	if(std::any_of(occupied.begin(), occupied.end(), isSamePosition)){
		throw std::invalid_argument("На одной клетке не может стоять несколько роботов");
	}
	occupied.push_back(position);
}
