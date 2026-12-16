#include "MessageLog.h"

#include <utility>

void MessageLog::onEvent(const GameEvent& event){
	messages_.push_back(event);
}

std::vector<GameEvent> MessageLog::takeMessages(){
	std::vector<GameEvent> messages = std::move(messages_);
	messages_.clear();
	return messages;
}
