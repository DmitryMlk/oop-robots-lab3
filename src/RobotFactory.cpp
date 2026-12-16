#include "RobotFactory.h"

#include <algorithm>
#include <stdexcept>

#include "Inventory.h"
#include "Team.h"

RobotFactory::RobotFactory() : randomEngine_(std::random_device{}()){}

std::unique_ptr<Robot> RobotFactory::createPlayer() const{
	auto player = std::make_unique<Robot>(Team::Player, PlayerCharacteristics);
	player->attachInventory(std::make_unique<Inventory>(InventoryCapacity));
	player->grantRankReward();
	return player;
}

std::unique_ptr<Robot> RobotFactory::createEnemy(int rank, int strengthPercent){
	if(rank < 1 || rank > MaxEnemyRank){
		throw std::invalid_argument("Ранг врага вне допустимого диапазона");
	}
	auto enemy = std::make_unique<Robot>(Team::Enemy, scaleEnemyCharacteristics(strengthPercent));
	enemy->raiseRankTo(rank);
	std::uniform_int_distribution<std::size_t> abilityDistribution(0, EnemyAbilities.size() - 1);
	enemy->getAbilities().add(abilityFactory_.create(EnemyAbilities[abilityDistribution(randomEngine_)]));
	return enemy;
}

std::unique_ptr<Robot> RobotFactory::restore(const RobotState& state) const{
	if(state.stats.health <= 0){
		throw std::invalid_argument("В сохранении не может быть уничтоженного робота");
	}
	auto robot = std::make_unique<Robot>(state.team, state.stats);
	restoreAbilities(*robot, state.abilities);
	restoreInventory(*robot, state);
	restoreStatuses(*robot, state.statuses);
	return robot;
}

RobotParams RobotFactory::scaleEnemyCharacteristics(int strengthPercent) const{
	if(strengthPercent < MinStrengthPercent || strengthPercent > MaxStrengthPercent){
		throw std::invalid_argument("Сила врагов вне допустимого диапазона");
	}
	RobotParams params = EnemyCharacteristics;
	params.maxHealth = std::max(1, params.maxHealth * strengthPercent / PercentBase);
	params.attackPower = std::max(1, params.attackPower * strengthPercent / PercentBase);
	return params;
}

void RobotFactory::restoreAbilities(Robot& robot, const std::vector<AbilityRecord>& abilities) const{
	for(const AbilityRecord& record : abilities){
		if(record.upgradeCount < 0 || record.upgradeCount > MaxAbilityUpgrades){
			throw std::invalid_argument("Количество улучшений способности вне допустимого диапазона");
		}
		std::unique_ptr<Ability> ability = abilityFactory_.create(record.kind);
		for(int upgrade = 0; upgrade < record.upgradeCount; ++upgrade){
			ability->upgrade();
		}
		robot.getAbilities().add(std::move(ability));
	}
}

void RobotFactory::restoreStatuses(Robot& robot, const std::vector<StatusRecord>& statuses) const{
	for(const StatusRecord& record : statuses){
		if(record.kind == StatusKind::ItemPickup){
			throw std::invalid_argument("Статус получения предмета не может висеть на роботе");
		}
		robot.addStatus(statusFactory_.create(record));
	}
}

void RobotFactory::restoreInventory(Robot& robot, const RobotState& state) const{
	if(state.inventoryCapacity == 0){
		if(!state.items.empty()){
			throw std::invalid_argument("Предметы не могут храниться у робота без инвентаря");
		}
		return;
	}
	if(state.inventoryCapacity > MaxInventoryCapacity){
		throw std::invalid_argument("Вместимость инвентаря вне допустимого диапазона");
	}
	auto inventory = std::make_unique<Inventory>(state.inventoryCapacity);
	for(ItemKind kind : state.items){
		if(!inventory->addItem(itemFactory_.create(kind))){
			throw std::invalid_argument("Предметов больше, чем вмещает инвентарь");
		}
	}
	robot.attachInventory(std::move(inventory));
}
