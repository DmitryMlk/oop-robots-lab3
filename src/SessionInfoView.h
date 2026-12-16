#ifndef ROBOT_GAME_SESSION_INFO_VIEW_H
#define ROBOT_GAME_SESSION_INFO_VIEW_H

#include <string>

#include "Ability.h"
#include "GameRenderer.h"
#include "GameSession.h"
#include "Level.h"
#include "Position.h"
#include "Robot.h"
#include "TextCatalog.h"

class SessionInfoView{
public:
	void renderHeader(const GameSession& session, RenderMode mode) const;
	void renderRobots(const Level& level) const;

private:
	void renderRobotInfo(const Robot& robot, const Position& position) const;
	void renderStatuses(const Robot& robot) const;
	void renderAbilities(const Robot& robot) const;
	void renderInventory(const Robot& robot) const;
	std::string describeAbility(const Ability& ability) const;

	TextCatalog catalog_;
};

#endif
