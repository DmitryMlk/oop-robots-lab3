#include "RegistryRobot.h"

#include <algorithm>
#include <iterator>
#include <stdexcept>

RegistryRobot::RegistryRobot(const PlayingField& field) : field_(field){}

bool RegistryRobot::canPlaceAt(const Position& position) const{
	return field_.contains(position)
		&& field_.getCell(position).isPassable()
		&& findRobotAt(position) == nullptr;
}

void RegistryRobot::addRobot(std::unique_ptr<Robot> robot, const Position& position){
	if(robot == nullptr){
		throw std::invalid_argument("Нельзя добавить несуществующего робота");
	}
	if(!canPlaceAt(position)){
		throw std::invalid_argument("На эту клетку нельзя поставить робота");
	}
	robot->setPosition(position);
	robotsByPosition_.emplace(position, std::move(robot));
}

void RegistryRobot::moveRobot(const Robot& robot, const Position& destination){
	if(findRobotAt(robot.getPosition()) != &robot){
		throw std::invalid_argument("Робот не находится на поле");
	}
	if(!canPlaceAt(destination)){
		throw std::invalid_argument("На эту клетку нельзя переместить робота");
	}
	auto node = robotsByPosition_.extract(robot.getPosition());
	node.key() = destination;
	node.mapped()->setPosition(destination);
	robotsByPosition_.insert(std::move(node));
}

void RegistryRobot::removeDestroyedRobots(){
	for(auto iterator = robotsByPosition_.begin(); iterator != robotsByPosition_.end();){
		if(iterator->second->isAlive()){
			++iterator;
		} else{
			iterator = robotsByPosition_.erase(iterator);
		}
	}
}

std::unique_ptr<Robot> RegistryRobot::extractRobot(const Robot& robot){
	if(findRobotAt(robot.getPosition()) != &robot){
		throw std::invalid_argument("Робот не находится на поле");
	}
	auto node = robotsByPosition_.extract(robot.getPosition());
	return std::move(node.mapped());
}

Robot* RegistryRobot::findRobotAt(const Position& position) const{
	auto iterator = robotsByPosition_.find(position);
	if(iterator == robotsByPosition_.end()){
		return nullptr;
	}
	return iterator->second.get();
}

std::vector<Robot*> RegistryRobot::getAllRobots() const{
	std::vector<Robot*> robots;
	for(const auto& [position, robot] : robotsByPosition_){
		robots.push_back(robot.get());
	}
	return robots;
}

std::vector<Robot*> RegistryRobot::getRobotsOfTeam(Team team) const{
	std::vector<Robot*> allRobots = getAllRobots();
	std::vector<Robot*> teamRobots;
	std::copy_if(allRobots.begin(), allRobots.end(), std::back_inserter(teamRobots), [team](const Robot* robot){ return robot->getTeam() == team; });
	return teamRobots;
}

Robot* RegistryRobot::findFirstOfTeam(Team team) const{
	std::vector<Robot*> teamRobots = getRobotsOfTeam(team);
	return teamRobots.empty() ? nullptr : teamRobots.front();
}

bool RegistryRobot::hasRobotsOfTeam(Team team) const{
	return findFirstOfTeam(team) != nullptr;
}
