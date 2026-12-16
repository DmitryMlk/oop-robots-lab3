#ifndef ROBOT_GAME_REGISTRY_ROBOT_H
#define ROBOT_GAME_REGISTRY_ROBOT_H

#include <map>
#include <memory>
#include <vector>

#include "PlayingField.h"
#include "Position.h"
#include "Robot.h"
#include "Team.h"

class RegistryRobot{
public:
	explicit RegistryRobot(const PlayingField& field);

	bool canPlaceAt(const Position& position) const;
	void addRobot(std::unique_ptr<Robot> robot, const Position& position);
	void moveRobot(const Robot& robot, const Position& destination);
	void removeDestroyedRobots();
	std::unique_ptr<Robot> extractRobot(const Robot& robot);

	Robot* findRobotAt(const Position& position) const;
	std::vector<Robot*> getAllRobots() const;
	std::vector<Robot*> getRobotsOfTeam(Team team) const;
	Robot* findFirstOfTeam(Team team) const;
	bool hasRobotsOfTeam(Team team) const;

private:
	const PlayingField& field_;
	std::map<Position, std::unique_ptr<Robot>> robotsByPosition_;
};

#endif
