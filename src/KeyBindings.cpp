#include "KeyBindings.h"

#include <cctype>
#include <set>
#include <stdexcept>
#include <string>

#include "TextCatalog.h"

KeyBindings::KeyBindings(){
	for(std::size_t index = 0; index < CommandCount; ++index){
		keys_[AllCommands[index]] = DefaultKeys[index];
	}
}

KeyBindings::KeyBindings(const std::map<PlayerCommand, char>& keys){
	TextCatalog catalog;
	std::set<char> usedKeys;
	for(PlayerCommand command : AllCommands){
		auto iterator = keys.find(command);
		if(iterator == keys.end()){
			throw std::invalid_argument("для команды «" + catalog.getCommandDescription(command) + "» не назначена клавиша");
		}
		char key = normalize(iterator->second);
		if(!std::isgraph(static_cast<unsigned char>(key))){
			throw std::invalid_argument("клавиша команды «" + catalog.getCommandDescription(command) + "» должна быть видимым символом");
		}
		if(!usedKeys.insert(key).second){
			throw std::invalid_argument(std::string("клавиша «") + key + "» назначена на несколько команд");
		}
		keys_[command] = key;
	}
}

std::optional<PlayerCommand> KeyBindings::findCommand(char key) const{
	char normalizedKey = normalize(key);
	for(const auto& [command, boundKey] : keys_){
		if(boundKey == normalizedKey){
			return command;
		}
	}
	return std::nullopt;
}

char KeyBindings::getKey(PlayerCommand command) const{
	return keys_.at(command);
}

const std::array<PlayerCommand, KeyBindings::CommandCount>& KeyBindings::getAllCommands() const{
	return AllCommands;
}

char KeyBindings::normalize(char key) const{
	return static_cast<char>(std::tolower(static_cast<unsigned char>(key)));
}
