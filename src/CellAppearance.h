#ifndef ROBOT_GAME_CELL_APPEARANCE_H
#define ROBOT_GAME_CELL_APPEARANCE_H

enum class ConsoleColor{
	Default,
	Red,
	Green,
	Yellow,
	Blue,
	Magenta,
	Cyan,
	White,
	Gray,
	HighlightRed,
	HighlightGreen,
	HighlightYellow,
	HighlightBlue,
	HighlightMagenta
};

enum class VisualEntity{
	Player,
	Enemy,
	Wall,
	Plain,
	Rough,
	Mountain,
	StatusCell,
	DoubleStatusCell
};

struct CellAppearance{
	char symbol;
	ConsoleColor color;
};

#endif
