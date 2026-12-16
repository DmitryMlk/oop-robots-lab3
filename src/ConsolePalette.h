#ifndef ROBOT_GAME_CONSOLE_PALETTE_H
#define ROBOT_GAME_CONSOLE_PALETTE_H

#include <array>
#include <optional>
#include <string>
#include <utility>

#include "CellAppearance.h"
#include "NameTable.h"

class ConsolePalette{
public:
	std::string paint(const CellAppearance& appearance) const;
	std::optional<ConsoleColor> findColor(const std::string& name) const;

private:
	std::string getEscapeCode(ConsoleColor color) const;

	static constexpr const char* ResetCode = "\033[0m";
	static constexpr NameTable<ConsoleColor, 14> ColorNames{std::array<std::pair<const char*, ConsoleColor>, 14>{{
		{"default", ConsoleColor::Default},
		{"red", ConsoleColor::Red},
		{"green", ConsoleColor::Green},
		{"yellow", ConsoleColor::Yellow},
		{"blue", ConsoleColor::Blue},
		{"magenta", ConsoleColor::Magenta},
		{"cyan", ConsoleColor::Cyan},
		{"white", ConsoleColor::White},
		{"gray", ConsoleColor::Gray},
		{"bg_red", ConsoleColor::HighlightRed},
		{"bg_green", ConsoleColor::HighlightGreen},
		{"bg_yellow", ConsoleColor::HighlightYellow},
		{"bg_blue", ConsoleColor::HighlightBlue},
		{"bg_magenta", ConsoleColor::HighlightMagenta}}}};
};

#endif
