#ifndef ROBOT_GAME_FILE_THEME_H
#define ROBOT_GAME_FILE_THEME_H

#include <array>
#include <istream>
#include <map>
#include <optional>
#include <string>
#include <utility>

#include "CellAppearance.h"
#include "ConsolePalette.h"
#include "GameRenderer.h"
#include "GameReporter.h"
#include "NameTable.h"
#include "StandardTheme.h"

class FileTheme{
public:
	FileTheme(const std::string& path, const GameReporter& reporter);

	CellAppearance getAppearance(RenderMode mode, VisualEntity entity) const;

private:
	using AppearanceKey = std::pair<RenderMode, VisualEntity>;

	std::map<AppearanceKey, CellAppearance> parse(std::istream& input) const;

	static constexpr NameTable<RenderMode, 4> ModeNames{std::array<std::pair<const char*, RenderMode>, 4>{{
		{"standard", RenderMode::Standard},
		{"enemies", RenderMode::HighlightEnemies},
		{"impassable", RenderMode::HighlightImpassable},
		{"statuses", RenderMode::HighlightStatusCells}}}};
	static constexpr NameTable<VisualEntity, 8> EntityNames{std::array<std::pair<const char*, VisualEntity>, 8>{{
		{"player", VisualEntity::Player},
		{"enemy", VisualEntity::Enemy},
		{"wall", VisualEntity::Wall},
		{"plain", VisualEntity::Plain},
		{"rough", VisualEntity::Rough},
		{"mountain", VisualEntity::Mountain},
		{"status", VisualEntity::StatusCell},
		{"double_status", VisualEntity::DoubleStatusCell}}}};

	std::map<AppearanceKey, CellAppearance> appearances_;
	StandardTheme fallbackTheme_;
	ConsolePalette palette_;
};

#endif
