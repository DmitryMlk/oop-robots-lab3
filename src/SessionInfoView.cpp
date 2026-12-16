#include "SessionInfoView.h"

#include <iostream>
#include <optional>
#include <vector>

#include "Team.h"

void SessionInfoView::renderHeader(const GameSession& session, RenderMode mode) const{
	const DifficultySettings& difficulty = session.getDifficulty();
	std::optional<int> levelCount = session.getLevelCount();
	std::cout << "\n========== Уровень " << session.getLevel().getNumber();
	if(levelCount){
		std::cout << " из " << *levelCount;
	}
	std::cout << " | Ход " << session.getTurnState().getTurnNumber() << " ==========\n"
			<< "Режим игры: " << catalog_.getModeName(session.getMode())
			<< " | сложность: " << catalog_.getDifficultyName(difficulty.getDifficulty())
			<< " | отображение: " << catalog_.getRenderModeName(mode) << '\n';
	for(GameModifier modifier : difficulty.getModifiers()){
		std::cout << "Модификатор: " << catalog_.getModifierDescription(modifier) << '\n';
	}
}

void SessionInfoView::renderRobots(const Level& level) const{
	const RegistryRobot& registry = level.getRegistry();
	for(const Robot* robot : registry.getAllRobots()){
		renderRobotInfo(*robot, robot->getPosition());
	}
	const Robot* player = level.findPlayer();
	if(player != nullptr){
		renderAbilities(*player);
		renderInventory(*player);
	}
}

void SessionInfoView::renderRobotInfo(const Robot& robot, const Position& position) const{
	std::string name = robot.getTeam() == Team::Player ? "Игрок" : "Враг ";
	std::cout << name << " (" << position.getX() << ", " << position.getY() << ")"
			<< " | ранг " << robot.getRank()
			<< " | HP " << robot.getHealth() << '/' << robot.getMaxHealth()
			<< " | атака " << robot.getAttackPower()
			<< " | энергия " << robot.getEnergy() << '/' << robot.getMaxEnergy()
			<< " | опыт " << robot.getExperience() << '/' << robot.getExperienceForNextRank()
			<< " | очки хода " << robot.getMovementPoints() << '/' << robot.getSpeed();
	renderStatuses(robot);
	std::cout << '\n';
}

void SessionInfoView::renderStatuses(const Robot& robot) const{
	std::vector<const Status*> statuses = robot.getStatuses().getActiveStatuses();
	if(statuses.empty()){
		return;
	}
	std::cout << " | статусы:";
	for(const Status* status : statuses){
		std::cout << ' ' << status->getName() << '(' << status->getStrength() << ')';
	}
}

void SessionInfoView::renderAbilities(const Robot& robot) const{
	const AbilityBook& abilities = robot.getAbilities();
	std::cout << "Способности:";
	if(abilities.getCount() == 0){
		std::cout << " нет";
	}
	std::cout << '\n';
	for(std::size_t index = 0; index < abilities.getCount(); ++index){
		std::cout << "  " << index + 1 << ") " << describeAbility(abilities.get(index)) << '\n';
	}
}

void SessionInfoView::renderInventory(const Robot& robot) const{
	const Inventory* inventory = robot.getInventory();
	if(inventory == nullptr){
		return;
	}
	std::cout << "Инвентарь (" << inventory->getItemCount() << '/' << inventory->getCapacity() << "):";
	for(std::size_t index = 0; index < inventory->getItemCount(); ++index){
		std::cout << "  " << index + 1 << ") " << inventory->getItem(index).getName();
	}
	std::cout << '\n';
}

std::string SessionInfoView::describeAbility(const Ability& ability) const{
	return ability.getName() + " [энергия " + std::to_string(ability.getEnergyCost()) + ", " + ability.getDescription()
		+ ", улучшений " + std::to_string(ability.getUpgradeCount()) + "]";
}
