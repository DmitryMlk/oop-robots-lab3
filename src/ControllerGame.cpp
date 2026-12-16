#include "ControllerGame.h"

#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

ControllerGame::ControllerGame(const InputConsole& input, const ChoiceDialog& choiceDialog, const DialogView& dialogView, const SettingsManager& settings, MessageLog& messageLog, const SaveManager& saveManager, const GameReporter& reporter, const KeyBindings& bindings)
	: input_(input),
	choiceDialog_(choiceDialog),
	dialogView_(dialogView),
	settings_(settings),
	messageLog_(messageLog),
	saveManager_(saveManager),
	reporter_(reporter),
	bindings_(bindings),
	renderMode_(RenderMode::Standard),
	quitRequested_(false){}

void ControllerGame::play(std::unique_ptr<GameSession> session){
	if(session == nullptr){
		throw std::invalid_argument("Нельзя начать игру без игровой сессии");
	}
	session_ = std::move(session);
	quitRequested_ = false;
	dialogView_.renderControls(bindings_);
	while(!quitRequested_){
		GamePhase phase = session_->getPhase();
		if(phase == GamePhase::Victory || phase == GamePhase::Defeat){
			finishGame();
			break;
		}
		renderScreen();
		if(phase == GamePhase::ChoosingReward){
			processRewardChoice();
		} else{
			processPlayerTurn();
		}
	}
	session_.reset();
}

void ControllerGame::executeCommand(const Command& command){
	switch(command.type){
		case CommandType::Move:
			session_->movePlayer(command.direction);
			break;
		case CommandType::UseAbility:
			session_->useAbility(command.index, command.target);
			break;
		case CommandType::UseItem:
			session_->useItem(command.index);
			break;
		case CommandType::EndTurn:
			session_->endTurn();
			break;
		case CommandType::SwitchRenderMode:
			switchRenderMode();
			break;
		case CommandType::Save:
			saveGame(command.text);
			break;
		case CommandType::Load:
			loadGame(command.text);
			break;
		case CommandType::QuitToMenu:
			quitToMenu();
			break;
		case CommandType::Invalid:
			reporter_.reportGameError(command.text);
			break;
	}
}

void ControllerGame::saveGame(const std::string& saveName){
	saveManager_.save(*session_, saveName);
}

void ControllerGame::loadGame(const std::string& saveName){
	std::unique_ptr<GameSession> loadedSession = saveManager_.load(saveName);
	if(loadedSession != nullptr){
		session_ = std::move(loadedSession);
	}
}

void ControllerGame::switchRenderMode(){
	renderMode_ = getNextRenderMode();
	reporter_.reportProgramInfo("Режим отображения: " + catalog_.getRenderModeName(renderMode_));
}

void ControllerGame::quitToMenu(){
	reporter_.reportProgramInfo("Выход из игры в главное меню");
	quitRequested_ = true;
}

RenderMode ControllerGame::getNextRenderMode() const{
	switch(renderMode_){
		case RenderMode::Standard:
			return RenderMode::HighlightEnemies;
		case RenderMode::HighlightEnemies:
			return RenderMode::HighlightImpassable;
		case RenderMode::HighlightImpassable:
			return RenderMode::HighlightStatusCells;
		case RenderMode::HighlightStatusCells:
			return RenderMode::Standard;
	}
	return RenderMode::Standard;
}

void ControllerGame::processPlayerTurn(){
	dialogView_.renderCommandPrompt();
	executeCommand(input_.readCommand());
}

void ControllerGame::processRewardChoice(){
	std::vector<RankReward> rewards = session_->getAvailableRewards();
	dialogView_.renderRewards(rewards);
	std::optional<int> choice = choiceDialog_.choose(static_cast<int>(rewards.size()));
	if(!choice){
		quitToMenu();
		return;
	}
	session_->chooseReward(static_cast<std::size_t>(*choice - 1));
}

void ControllerGame::finishGame(){
	renderScreen();
	dialogView_.renderGameOver(session_->getPhase());
	reporter_.reportProgramInfo(session_->getPhase() == GamePhase::Victory ? "Игра завершена победой, возврат в меню" : "Игра завершена поражением, возврат в меню");
	dialogView_.renderMessages(messageLog_.takeMessages());
}

void ControllerGame::renderScreen(){
	settings_.getRenderer().renderGame(*session_, renderMode_);
	dialogView_.renderMessages(messageLog_.takeMessages());
}
