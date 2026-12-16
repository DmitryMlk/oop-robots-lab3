#ifndef ROBOT_GAME_FIELD_CELL_H
#define ROBOT_GAME_FIELD_CELL_H

#include <cstddef>
#include <memory>
#include <vector>

#include "Status.h"

class FieldCell{
public:
	static constexpr int MinMovementCost = 1;
	static constexpr int MaxMovementCost = 3;
	static constexpr std::size_t MaxStatusCount = 2;

	FieldCell();
	FieldCell(bool passable, int movementCost);
	FieldCell(const FieldCell& other);
	FieldCell& operator=(const FieldCell& other);
	FieldCell(FieldCell&& other) = default;
	FieldCell& operator=(FieldCell&& other) = default;

	bool isPassable() const;
	int getMovementCost() const;

	std::size_t getStatusCount() const;
	const Status& getStatus(std::size_t index) const;
	void addStatus(std::unique_ptr<Status> status);
	void removeStatus(std::size_t index);

private:
	bool passable_;
	int movementCost_;
	std::vector<std::unique_ptr<Status>> statuses_;
};

#endif
