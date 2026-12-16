#include "StandardTheme.h"

CellAppearance StandardTheme::getAppearance(RenderMode mode, VisualEntity entity) const{
	ConsoleColor highlightColor = getHighlightColor(mode, entity);
	ConsoleColor color = highlightColor != ConsoleColor::Default ? highlightColor : getBaseColor(entity);
	return CellAppearance{getSymbol(entity), color};
}

char StandardTheme::getSymbol(VisualEntity entity) const{
	switch(entity){
		case VisualEntity::Player: return '@';
		case VisualEntity::Enemy: return 'E';
		case VisualEntity::Wall: return '#';
		case VisualEntity::Plain: return '.';
		case VisualEntity::Rough: return '~';
		case VisualEntity::Mountain: return '^';
		case VisualEntity::StatusCell: return '1';
		case VisualEntity::DoubleStatusCell: return '2';
	}
	return '?';
}

ConsoleColor StandardTheme::getBaseColor(VisualEntity entity) const{
	switch(entity){
		case VisualEntity::Player: return ConsoleColor::Green;
		case VisualEntity::Enemy: return ConsoleColor::Red;
		case VisualEntity::Wall: return ConsoleColor::Gray;
		default: return ConsoleColor::Default;
	}
}

ConsoleColor StandardTheme::getHighlightColor(RenderMode mode, VisualEntity entity) const{
	switch(mode){
		case RenderMode::Standard:
			break;
		case RenderMode::HighlightEnemies:
			return entity == VisualEntity::Enemy ? ConsoleColor::HighlightRed : ConsoleColor::Default;
		case RenderMode::HighlightImpassable:
			return entity == VisualEntity::Wall ? ConsoleColor::HighlightBlue : ConsoleColor::Default;
		case RenderMode::HighlightStatusCells:
			if(entity == VisualEntity::StatusCell){
				return ConsoleColor::HighlightYellow;
			}
			return entity == VisualEntity::DoubleStatusCell ? ConsoleColor::HighlightMagenta : ConsoleColor::Default;
	}
	return ConsoleColor::Default;
}
