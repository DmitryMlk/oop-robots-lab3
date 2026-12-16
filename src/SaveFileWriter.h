#ifndef ROBOT_GAME_SAVE_FILE_WRITER_H
#define ROBOT_GAME_SAVE_FILE_WRITER_H

#include <sstream>
#include <string>

#include "FieldCell.h"
#include "GameSnapshot.h"
#include "PlacedRobotState.h"
#include "StatusRecord.h"

class SaveFileWriter{
public:
	std::string write(const GameSnapshot& snapshot) const;

private:
	void writeField(std::ostringstream& output, const PlayingField& field) const;
	void writeCell(std::ostringstream& output, const FieldCell& cell) const;
	void writeRobot(std::ostringstream& output, const PlacedRobotState& robot) const;
	void writeStatus(std::ostringstream& output, const StatusRecord& record) const;
};

#endif
