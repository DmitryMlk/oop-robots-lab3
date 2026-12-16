#include "GeneratorLevel.h"

#include <algorithm>
#include <set>
#include <stdexcept>

GeneratorLevel::GeneratorLevel() : randomEngine_(std::random_device{}()){}

LevelLayout GeneratorLevel::generate(const LevelParameters& parameters){
	if(parameters.enemyCount <= 0){
		throw std::invalid_argument("Количество врагов должно быть положительным");
	}
	for(int attempt = 0; attempt < MaxFieldAttempts; ++attempt){
		std::optional<LevelLayout> layout = tryPlaceRobots(generateField(parameters), parameters);
		if(layout){
			return std::move(*layout);
		}
	}
	throw std::runtime_error("Не удалось сгенерировать уровень с нужным количеством врагов");
}

PlayingField GeneratorLevel::generateField(const LevelParameters& parameters){
	PlayingField field(parameters.width, parameters.height);
	for(int y = 0; y < parameters.height; ++y){
		for(int x = 0; x < parameters.width; ++x){
			field.setCell(Position(x, y), createRandomCell(parameters));
		}
	}
	return field;
}

std::optional<LevelLayout> GeneratorLevel::tryPlaceRobots(const PlayingField& field, const LevelParameters& parameters){
	std::vector<Position> passablePositions = collectPassablePositions(field);
	for(int attempt = 0; attempt < MaxPlacementAttempts && !passablePositions.empty(); ++attempt){
		Position playerPosition = passablePositions[getRandomIndex(passablePositions.size())];
		std::vector<Position> enemyPositions = findEnemyPositions(field, playerPosition);
		if(static_cast<int>(enemyPositions.size()) < parameters.enemyCount){
			continue;
		}
		std::vector<EnemySpawn> enemies;
		for(int enemyIndex = 0; enemyIndex < parameters.enemyCount; ++enemyIndex){
			enemies.push_back(EnemySpawn{enemyPositions[enemyIndex], parameters.enemyRank});
		}
		return LevelLayout(field, playerPosition, enemies);
	}
	return std::nullopt;
}

FieldCell GeneratorLevel::createRandomCell(const LevelParameters& parameters){
	FieldCell cell = createRandomTerrain();
	if(!cell.isPassable()){
		return cell;
	}
	int statusCount = statusGenerator_.rollCellStatusCount(parameters.singleStatusChancePercent, parameters.doubleStatusChancePercent);
	for(int statusIndex = 0; statusIndex < statusCount; ++statusIndex){
		cell.addStatus(statusGenerator_.createRandomStatus());
	}
	return cell;
}

FieldCell GeneratorLevel::createRandomTerrain(){
	std::uniform_int_distribution<int> percentDistribution(0, 99);
	int roll = percentDistribution(randomEngine_);

	if(roll < WallChancePercent){
		return FieldCell(false, FieldCell::MinMovementCost);
	}
	roll -= WallChancePercent;
	if(roll < RoughTerrainChancePercent){
		return FieldCell(true, RoughTerrainMovementCost);
	}
	roll -= RoughTerrainChancePercent;
	if(roll < HardTerrainChancePercent){
		return FieldCell(true, FieldCell::MaxMovementCost);
	}
	return FieldCell();
}

std::vector<Position> GeneratorLevel::collectPassablePositions(const PlayingField& field) const{
	std::vector<Position> positions;
	for(int y = 0; y < field.getHeight(); ++y){
		for(int x = 0; x < field.getWidth(); ++x){
			Position position(x, y);
			if(field.getCell(position).isPassable()){
				positions.push_back(position);
			}
		}
	}
	return positions;
}

std::vector<Position> GeneratorLevel::collectReachablePositions(const PlayingField& field, const Position& start) const{
	std::vector<Position> reachablePositions{start};
	std::set<Position> visitedPositions{start};

	for(std::size_t index = 0; index < reachablePositions.size(); ++index){
		Position current = reachablePositions[index];
		for(Direction direction : AllDirections){
			Position neighbor = current.shifted(direction);
			bool isWalkable = field.contains(neighbor) && field.getCell(neighbor).isPassable();
			if(isWalkable && visitedPositions.insert(neighbor).second){
				reachablePositions.push_back(neighbor);
			}
		}
	}
	return reachablePositions;
}

std::vector<Position> GeneratorLevel::findEnemyPositions(const PlayingField& field, const Position& playerPosition){
	std::vector<Position> candidates;
	for(const Position& position : collectReachablePositions(field, playerPosition)){
		if(position.manhattanDistanceTo(playerPosition) >= MinEnemyDistanceFromPlayer){
			candidates.push_back(position);
		}
	}
	std::shuffle(candidates.begin(), candidates.end(), randomEngine_);
	return candidates;
}

std::size_t GeneratorLevel::getRandomIndex(std::size_t size){
	std::uniform_int_distribution<std::size_t> indexDistribution(0, size - 1);
	return indexDistribution(randomEngine_);
}
