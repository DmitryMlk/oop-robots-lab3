#include "SaveFileWriter.h"

#include "SaveFormat.h"

std::string SaveFileWriter::write(const GameSnapshot& snapshot) const{
	std::ostringstream output;
	output << SaveFormat::Signature << ' ' << SaveFormat::Version << '\n'
		<< "MODE " << static_cast<int>(snapshot.mode) << '\n'
		<< "DIFFICULTY " << static_cast<int>(snapshot.difficulty.getDifficulty()) << '\n'
		<< "MODIFIERS " << snapshot.difficulty.getModifiers().size();
	for(GameModifier modifier : snapshot.difficulty.getModifiers()){
		output << ' ' << static_cast<int>(modifier);
	}
	output << '\n'
		<< "LEVEL " << snapshot.levelNumber << '\n'
		<< "TURN " << snapshot.turn.getTurnNumber() << ' ' << snapshot.turn.getAbilityUses() << '\n';
	writeField(output, snapshot.field);
	output << "ROBOTS " << snapshot.robots.size() << '\n';
	for(const PlacedRobotState& robot : snapshot.robots){
		writeRobot(output, robot);
	}
	output << "END\n";
	return output.str();
}

void SaveFileWriter::writeField(std::ostringstream& output, const PlayingField& field) const{
	output << "FIELD " << field.getWidth() << ' ' << field.getHeight() << '\n';
	for(int y = 0; y < field.getHeight(); ++y){
		for(int x = 0; x < field.getWidth(); ++x){
			writeCell(output, field.getCell(Position(x, y)));
		}
	}
}

void SaveFileWriter::writeCell(std::ostringstream& output, const FieldCell& cell) const{
	output << "CELL " << (cell.isPassable() ? 1 : 0) << ' ' << cell.getMovementCost() << ' ' << cell.getStatusCount();
	for(std::size_t index = 0; index < cell.getStatusCount(); ++index){
		writeStatus(output, cell.getStatus(index).toRecord());
	}
	output << '\n';
}

void SaveFileWriter::writeRobot(std::ostringstream& output, const PlacedRobotState& robot) const{
	const RobotState& state = robot.state;
	const RobotStats& stats = state.stats;
	output << "ROBOT " << robot.position.getX() << ' ' << robot.position.getY() << ' ' << static_cast<int>(state.team)
		<< ' ' << stats.health << ' ' << stats.maxHealth << ' ' << stats.energy << ' ' << stats.maxEnergy
		<< ' ' << stats.movementPoints << ' ' << stats.speed << ' ' << stats.attackPower
		<< ' ' << stats.experience << ' ' << stats.experienceForNextRank << ' ' << stats.rank
		<< ' ' << stats.pendingRankRewards << '\n';
	output << "ABILITIES " << state.abilities.size();
	for(const AbilityRecord& ability : state.abilities){
		output << ' ' << static_cast<int>(ability.kind) << ' ' << ability.upgradeCount;
	}
	output << "\nSTATUSES " << state.statuses.size();
	for(const StatusRecord& status : state.statuses){
		writeStatus(output, status);
	}
	output << "\nINVENTORY " << state.inventoryCapacity << ' ' << state.items.size();
	for(ItemKind item : state.items){
		output << ' ' << static_cast<int>(item);
	}
	output << '\n';
}

void SaveFileWriter::writeStatus(std::ostringstream& output, const StatusRecord& record) const{
	output << ' ' << static_cast<int>(record.kind) << ' ' << record.strength << ' ' << record.parameter;
}
