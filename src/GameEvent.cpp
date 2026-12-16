#include "GameEvent.h"

#include <utility>

GameEvent::GameEvent(LogLevel level, std::string message) : level_(level), message_(std::move(message)){}

LogLevel GameEvent::getLevel() const{
	return level_;
}

const std::string& GameEvent::getMessage() const{
	return message_;
}
