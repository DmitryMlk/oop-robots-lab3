#include "Position.h"

#include <algorithm>
#include <cstdlib>

Position::Position(int x, int y) : x_(x), y_(y){}

int Position::getX() const{
	return x_;
}

int Position::getY() const{
	return y_;
}

Position Position::shifted(Direction direction) const{
	switch(direction){
		case Direction::Up:
			return Position(x_, y_ - 1);
		case Direction::Down:
			return Position(x_, y_ + 1);
		case Direction::Left:
			return Position(x_ - 1, y_);
		case Direction::Right:
			return Position(x_ + 1, y_);
	}
	return *this;
}

int Position::manhattanDistanceTo(const Position& other) const{
	return std::abs(x_ - other.x_) + std::abs(y_ - other.y_);
}

int Position::chebyshevDistanceTo(const Position& other) const{
	return std::max(std::abs(x_ - other.x_), std::abs(y_ - other.y_));
}

bool Position::operator<(const Position& other) const{
	if(y_ != other.y_){
		return y_ < other.y_;
	}
	return x_ < other.x_;
}
