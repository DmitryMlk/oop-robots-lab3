#ifndef ROBOT_GAME_GENERATOR_LEVEL_H
#define ROBOT_GAME_GENERATOR_LEVEL_H

#include <array>
#include <cstddef>
#include <optional>
#include <random>
#include <vector>

#include "Direction.h"
#include "FieldCell.h"
#include "GeneratorStatus.h"
#include "LevelLayout.h"
#include "LevelParameters.h"
#include "PlayingField.h"
#include "Position.h"

class GeneratorLevel{
public:
	GeneratorLevel();

	LevelLayout generate(const LevelParameters& parameters);

private:
	PlayingField generateField(const LevelParameters& parameters);
	std::optional<LevelLayout> tryPlaceRobots(const PlayingField& field, const LevelParameters& parameters);
	FieldCell createRandomCell(const LevelParameters& parameters);
	FieldCell createRandomTerrain();
	std::vector<Position> collectPassablePositions(const PlayingField& field) const;
	std::vector<Position> collectReachablePositions(const PlayingField& field, const Position& start) const;
	std::vector<Position> findEnemyPositions(const PlayingField& field, const Position& playerPosition);
	std::size_t getRandomIndex(std::size_t size);

	static constexpr int WallChancePercent = 15;
	static constexpr int RoughTerrainChancePercent = 15;
	static constexpr int HardTerrainChancePercent = 8;
	static constexpr int RoughTerrainMovementCost = 2;
	static constexpr int MinEnemyDistanceFromPlayer = 4;
	static constexpr int MaxFieldAttempts = 20;
	static constexpr int MaxPlacementAttempts = 50;

	static constexpr std::array<Direction, 4> AllDirections{
		Direction::Up, Direction::Down, Direction::Left, Direction::Right};

	std::mt19937 randomEngine_;
	GeneratorStatus statusGenerator_;
};

#endif
