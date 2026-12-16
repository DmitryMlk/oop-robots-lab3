#ifndef ROBOT_GAME_ROBOT_H
#define ROBOT_GAME_ROBOT_H

#include <memory>

#include "AbilityBook.h"
#include "Inventory.h"
#include "LimitedValue.h"
#include "Position.h"
#include "RobotParams.h"
#include "RobotState.h"
#include "RobotStats.h"
#include "Status.h"
#include "StatusSet.h"
#include "Team.h"

class Robot{
public:
	Robot(Team team, const RobotParams& characteristics);
	Robot(Team team, const RobotStats& stats);

	Team getTeam() const;
	const Position& getPosition() const;
	bool isAlive() const;
	bool isEnemyOf(const Robot& other) const;

	int getHealth() const;
	int getMaxHealth() const;
	int getAttackPower() const;
	int getEnergy() const;
	int getMaxEnergy() const;
	int getExperience() const;
	int getExperienceForNextRank() const;
	int getRank() const;
	int getSpeed() const;
	int getMovementPoints() const;
	int getExperienceReward() const;

	void takeDamage(int damage);
	void restoreHealth(int amount);
	bool spendEnergy(int amount);
	void restoreEnergy(int amount);
	bool spendMovementPoints(int amount);
	void changeAttackPower(int delta);
	void changeSpeed(int delta);
	void gainExperience(int amount);

	bool interactWith(Robot& other);
	void dealDamage(Robot& target, int damage);
	void recoverAfterTurn();
	void restoreFullEnergy();
	void raiseRankTo(int rank);

	AbilityBook& getAbilities();
	const AbilityBook& getAbilities() const;

	void addStatus(std::unique_ptr<Status> status);
	bool isActionBlocked(RobotAction action);
	const StatusSet& getStatuses() const;
	void clearStatuses();

	void attachInventory(std::unique_ptr<Inventory> inventory);
	Inventory* getInventory();
	const Inventory* getInventory() const;

	bool hasRankReward() const;
	bool takeRankReward();
	void grantRankReward();

	RobotStats captureStats() const;
	RobotState captureState() const;

private:
	friend class RegistryRobot;

	void setPosition(const Position& position);
	void rankUp();
	void validateCharacteristics() const;

	static constexpr int MinAttackPower = 1;
	static constexpr int MaxAttackPower = 1000;
	static constexpr int MinSpeed = 1;
	static constexpr int MaxSpeed = 10;
	static constexpr int InteractionEnergyCost = 10;
	static constexpr int HealAmount = 15;
	static constexpr int EnergyRegeneration = 10;
	static constexpr int HealthBonusPerRank = 20;
	static constexpr int AttackBonusPerRank = 5;
	static constexpr int EnergyBonusPerRank = 10;
	static constexpr int ExperienceIncreasePerRank = 50;
	static constexpr int RanksPerSpeedBonus = 2;
	static constexpr int ExperienceRewardPerRank = 40;

	Team team_;
	Position position_;
	LimitedValue health_;
	LimitedValue energy_;
	LimitedValue movementPoints_;
	int attackPower_;
	int experience_;
	int experienceForNextRank_;
	int rank_;
	int pendingRankRewards_;
	AbilityBook abilities_;
	StatusSet statuses_;
	std::unique_ptr<Inventory> inventory_;
};

#endif
