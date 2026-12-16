#ifndef ROBOT_GAME_GENERATOR_STATUS_H
#define ROBOT_GAME_GENERATOR_STATUS_H

#include <array>
#include <memory>
#include <random>

#include "Status.h"
#include "StatusFactory.h"
#include "StatusRecord.h"

class GeneratorStatus{
public:
	GeneratorStatus();

	std::unique_ptr<Status> createRandomStatus();
	std::unique_ptr<Status> createStatus(StatusKind kind);
	int rollCellStatusCount(int singleStatusChancePercent, int doubleStatusChancePercent);

private:
	StatusRecord createDefaultRecord(StatusKind kind);
	int rollPercent();

	static constexpr std::array<StatusKind, 5> RandomStatusKinds{
		StatusKind::Slow, StatusKind::Overload, StatusKind::Burning, StatusKind::Shield, StatusKind::ItemPickup};

	static constexpr int SlowTurns = 1;
	static constexpr int BurningTurns = 3;
	static constexpr int BurningDamage = 5;
	static constexpr int ShieldCapacity = 15;
	static constexpr int AttackBoostTurns = 3;
	static constexpr int AttackBoostBonus = 10;

	std::mt19937 randomEngine_;
	StatusFactory statusFactory_;
};

#endif
