#ifndef ROBOT_GAME_POSITION_H
#define ROBOT_GAME_POSITION_H

#include "Direction.h"

class Position{
public:
	Position(int x, int y);

	int getX() const;
	int getY() const;

	Position shifted(Direction direction) const;
	int manhattanDistanceTo(const Position& other) const;
	int chebyshevDistanceTo(const Position& other) const;

	bool operator<(const Position& other) const;

private:
	int x_;
	int y_;
};

#endif
