#include "InputConsole.h"

#include <iostream>

InputConsole::InputConsole(const KeyBindings& bindings) : bindings_(bindings){}

Command InputConsole::readCommand() const{
	std::optional<std::string> line = readLine();
	while(line && line->find_first_not_of(" \t") == std::string::npos){
		line = readLine();
	}
	if(!line){
		return makeCommand(CommandType::QuitToMenu);
	}
	std::istringstream arguments(*line);
	char key = 0;
	arguments >> key;
	std::optional<PlayerCommand> command = bindings_.findCommand(key);
	if(!command){
		return makeCommand(CommandType::Invalid, std::string("Неизвестная команда «") + key + "»");
	}
	return createCommand(*command, arguments);
}

std::optional<int> InputConsole::readNumber() const{
	std::optional<std::string> line = readLine();
	if(!line){
		return std::nullopt;
	}
	std::istringstream stream(*line);
	int number = 0;
	std::string rest;
	if(!(stream >> number) || (stream >> rest)){
		return std::nullopt;
	}
	return number;
}

bool InputConsole::isClosed() const{
	return std::cin.eof();
}

std::optional<std::string> InputConsole::readLine() const{
	std::string line;
	if(!std::getline(std::cin, line)){
		return std::nullopt;
	}
	if(!line.empty() && line.back() == '\r'){
		line.pop_back();
	}
	return line;
}

Command InputConsole::createCommand(PlayerCommand command, std::istringstream& arguments) const{
	switch(command){
		case PlayerCommand::MoveUp:
			return makeMoveCommand(Direction::Up);
		case PlayerCommand::MoveDown:
			return makeMoveCommand(Direction::Down);
		case PlayerCommand::MoveLeft:
			return makeMoveCommand(Direction::Left);
		case PlayerCommand::MoveRight:
			return makeMoveCommand(Direction::Right);
		case PlayerCommand::UseAbility:
			return createAbilityCommand(arguments);
		case PlayerCommand::UseItem:
			return createItemCommand(arguments);
		case PlayerCommand::EndTurn:
			return makeCommand(CommandType::EndTurn);
		case PlayerCommand::SwitchRenderMode:
			return makeCommand(CommandType::SwitchRenderMode);
		case PlayerCommand::Save:
			return makeCommand(CommandType::Save, readSaveName(arguments));
		case PlayerCommand::Load:
			return makeCommand(CommandType::Load, readSaveName(arguments));
		case PlayerCommand::QuitToMenu:
			return makeCommand(CommandType::QuitToMenu);
	}
	return makeCommand(CommandType::Invalid, "Неизвестная команда");
}

Command InputConsole::createAbilityCommand(std::istringstream& arguments) const{
	std::optional<std::size_t> index = readIndex(arguments);
	if(!index){
		return makeCommand(CommandType::Invalid, "Укажите номер способности, например: " + std::string(1, bindings_.getKey(PlayerCommand::UseAbility)) + " 1 [x y]");
	}
	int x = 0;
	int y = 0;
	if(!(arguments >> x)){
		Command command = makeCommand(CommandType::UseAbility);
		command.index = *index;
		return command;
	}
	if(!(arguments >> y)){
		return makeCommand(CommandType::Invalid, "Координаты цели нужно вводить парой: x y");
	}
	Command command = makeCommand(CommandType::UseAbility);
	command.index = *index;
	command.target = Position(x, y);
	return command;
}

Command InputConsole::createItemCommand(std::istringstream& arguments) const{
	std::optional<std::size_t> index = readIndex(arguments);
	if(!index){
		return makeCommand(CommandType::Invalid, "Укажите номер предмета, например: " + std::string(1, bindings_.getKey(PlayerCommand::UseItem)) + " 1");
	}
	Command command = makeCommand(CommandType::UseItem);
	command.index = *index;
	return command;
}

std::optional<std::size_t> InputConsole::readIndex(std::istringstream& arguments) const{
	int number = 0;
	if(!(arguments >> number) || number < 1){
		return std::nullopt;
	}
	return static_cast<std::size_t>(number - 1);
}

std::string InputConsole::readSaveName(std::istringstream& arguments) const{
	std::string saveName;
	arguments >> saveName;
	return saveName;
}

Command InputConsole::makeCommand(CommandType type, const std::string& text) const{
	Command command;
	command.type = type;
	command.text = text;
	return command;
}

Command InputConsole::makeMoveCommand(Direction direction) const{
	Command command = makeCommand(CommandType::Move);
	command.direction = direction;
	return command;
}
