#ifndef ROBOT_GAME_RENDERER_CONSOLE_H
#define ROBOT_GAME_RENDERER_CONSOLE_H

#include <array>
#include <iostream>
#include <string>
#include <utility>

#include "CellAppearance.h"
#include "ConsolePalette.h"
#include "GameRenderer.h"
#include "GameSession.h"
#include "Level.h"
#include "SessionInfoView.h"
#include "TextCatalog.h"
#include "VisualEntityResolver.h"

// Theme задаёт внешний вид сущностей: CellAppearance getAppearance(RenderMode, VisualEntity) const
template<typename Theme>
class RendererConsole : public GameRenderer{
public:
	explicit RendererConsole(Theme theme) : theme_(std::move(theme)){}

	void renderGame(const GameSession& session, RenderMode mode) const override{
		infoView_.renderHeader(session, mode);
		renderLegend(mode);
		renderField(session.getLevel(), mode);
		infoView_.renderRobots(session.getLevel());
	}

private:
	void renderLegend(RenderMode mode) const{
		std::cout << "Легенда:";
		for(VisualEntity entity : LegendEntities){
			bool isStatusEntity = entity == VisualEntity::StatusCell || entity == VisualEntity::DoubleStatusCell;
			if(!isStatusEntity || mode == RenderMode::HighlightStatusCells){
				std::cout << ' ' << paint(mode, entity) << " - " << catalog_.getEntityName(entity) << ';';
			}
		}
		std::cout << '\n';
	}

	void renderField(const Level& level, RenderMode mode) const{
		const PlayingField& field = level.getField();
		std::cout << "    ";
		for(int x = 0; x < field.getWidth(); ++x){
			std::cout << (x >= 10 ? static_cast<char>('0' + x / 10) : ' ') << ' ';
		}
		std::cout << "\n    ";
		for(int x = 0; x < field.getWidth(); ++x){
			std::cout << x % 10 << ' ';
		}
		std::cout << '\n';
		for(int y = 0; y < field.getHeight(); ++y){
			std::cout << (y < 10 ? "  " : " ") << y << ' ';
			for(int x = 0; x < field.getWidth(); ++x){
				Position position(x, y);
				const Robot* robot = level.getRegistry().findRobotAt(position);
				std::cout << paint(mode, resolver_.resolve(field.getCell(position), robot, mode)) << ' ';
			}
			std::cout << '\n';
		}
	}

	std::string paint(RenderMode mode, VisualEntity entity) const{
		return palette_.paint(theme_.getAppearance(mode, entity));
	}

	static constexpr std::array<VisualEntity, 8> LegendEntities{
		VisualEntity::Player, VisualEntity::Enemy, VisualEntity::Wall, VisualEntity::Plain,
		VisualEntity::Rough, VisualEntity::Mountain, VisualEntity::StatusCell, VisualEntity::DoubleStatusCell};

	Theme theme_;
	ConsolePalette palette_;
	VisualEntityResolver resolver_;
	SessionInfoView infoView_;
	TextCatalog catalog_;
};

#endif
