#include "ConsolePalette.h"

std::string ConsolePalette::paint(const CellAppearance& appearance) const{
	std::string symbol(1, appearance.symbol);
	if(appearance.color == ConsoleColor::Default){
		return symbol;
	}
	return getEscapeCode(appearance.color) + symbol + ResetCode;
}

std::optional<ConsoleColor> ConsolePalette::findColor(const std::string& name) const{
	return ColorNames.find(name);
}

std::string ConsolePalette::getEscapeCode(ConsoleColor color) const{
	switch(color){
		case ConsoleColor::Default: return "";
		case ConsoleColor::Red: return "\033[1;31m";
		case ConsoleColor::Green: return "\033[1;32m";
		case ConsoleColor::Yellow: return "\033[1;33m";
		case ConsoleColor::Blue: return "\033[1;34m";
		case ConsoleColor::Magenta: return "\033[1;35m";
		case ConsoleColor::Cyan: return "\033[1;36m";
		case ConsoleColor::White: return "\033[1;37m";
		case ConsoleColor::Gray: return "\033[90m";
		case ConsoleColor::HighlightRed: return "\033[1;37;41m";
		case ConsoleColor::HighlightGreen: return "\033[1;30;42m";
		case ConsoleColor::HighlightYellow: return "\033[1;30;43m";
		case ConsoleColor::HighlightBlue: return "\033[1;37;44m";
		case ConsoleColor::HighlightMagenta: return "\033[1;37;45m";
	}
	return "";
}
