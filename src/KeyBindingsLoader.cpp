#include "KeyBindingsLoader.h"

#include <fstream>
#include <sstream>
#include <stdexcept>

KeyBindingsLoader::KeyBindingsLoader(const GameReporter& reporter) : reporter_(reporter){}

KeyBindings KeyBindingsLoader::load(const std::string& path) const{
	std::ifstream file(path);
	if(!file){
		reporter_.reportProgramError("Файл управления " + path + " не найден. Установлено управление по умолчанию");
		return KeyBindings();
	}
	try{
		KeyBindings bindings(parse(file));
		reporter_.reportProgramInfo("Управление загружено из файла " + path);
		return bindings;
	} catch(const std::exception& error){
		reporter_.reportProgramError("Файл управления " + path + " некорректен: " + error.what() + ". Установлено управление по умолчанию");
		return KeyBindings();
	}
}

std::map<PlayerCommand, char> KeyBindingsLoader::parse(std::istream& input) const{
	std::map<PlayerCommand, char> keys;
	std::string line;
	int lineNumber = 0;
	while(std::getline(input, line)){
		++lineNumber;
		std::istringstream stream(line);
		std::string name;
		if(!(stream >> name) || name.front() == '#'){
			continue;
		}
		std::string separator;
		std::string key;
		std::string rest;
		if(!(stream >> separator >> key) || separator != "=" || key.size() != 1 || (stream >> rest)){
			throw std::invalid_argument("строка " + std::to_string(lineNumber) + ": ожидалось «команда = клавиша»");
		}
		std::optional<PlayerCommand> command = CommandNames.find(name);
		if(!command){
			throw std::invalid_argument("строка " + std::to_string(lineNumber) + ": неизвестная команда «" + name + "»");
		}
		if(!keys.emplace(*command, key.front()).second){
			throw std::invalid_argument("на команду «" + name + "» назначено несколько клавиш");
		}
	}
	return keys;
}
