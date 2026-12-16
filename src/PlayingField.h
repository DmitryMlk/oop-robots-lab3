#ifndef ROBOT_GAME_PLAYING_FIELD_H
#define ROBOT_GAME_PLAYING_FIELD_H

#include <vector>

#include "FieldCell.h"
#include "Position.h"

class PlayingField{
public:
	static constexpr int MinSize = 5;
	static constexpr int MaxSize = 30;

	PlayingField(int width, int height);

	int getWidth() const;
	int getHeight() const;
	bool contains(const Position& position) const;

	const FieldCell& getCell(const Position& position) const;
	FieldCell& getCell(const Position& position);
	void setCell(const Position& position, const FieldCell& cell);

private:
	int toIndex(const Position& position) const;

	int width_;
	int height_;
	std::vector<FieldCell> cells_;
};

#endif
