#include "Application.h"

#include <memory>
#include <string>

Application::Application()
	: reporter_(eventBus_),
	input_(keyBindings_),
	choiceDialog_(input_, dialogView_),
	settings_(eventBus_, reporter_, choiceDialog_, dialogView_, ThemePath, LogsDirectory),
	sessionFactory_(reporter_, FixedLevelsPath),
	saveManager_(sessionFactory_, reporter_, SavesDirectory),
	randomEngine_(std::random_device{}()),
	gameController_(input_, choiceDialog_, dialogView_, settings_, messageLog_, saveManager_, reporter_, keyBindings_){
	eventBus_.subscribe(messageLog_);
}

void Application::run(){
	reporter_.reportProgramInfo("Программа запущена");
	keyBindings_ = KeyBindingsLoader(reporter_).load(ControlsPath);
	bool isRunning = true;
	while(isRunning){
		dialogView_.renderMessages(messageLog_.takeMessages());
		dialogView_.renderMainMenu();
		std::optional<int> choice = choiceDialog_.choose(MainMenuOptionCount);
		isRunning = choice && processMainMenuChoice(*choice);
	}
	reporter_.reportProgramInfo("Программа завершена");
}

bool Application::processMainMenuChoice(int choice){
	switch(choice){
		case 1:
			startNewGame();
			return true;
		case 2:
			loadGame();
			return true;
		case 3:
			settings_.open();
			return true;
		default:
			return false;
	}
}

void Application::startNewGame(){
	std::optional<GameMode> mode = chooseMode();
	if(!mode){
		return;
	}
	std::optional<Difficulty> difficulty = chooseDifficulty();
	if(!difficulty){
		return;
	}
	DifficultySettings settings(*difficulty, randomEngine_);
	std::unique_ptr<GameSession> session;
	try{
		session = sessionFactory_.createNewGame(*mode, settings);
	} catch(const std::exception& error){
		reporter_.reportProgramError(std::string("Не удалось начать новую игру: ") + error.what());
		return;
	}
	reporter_.reportProgramInfo("Начата новая игра: " + catalog_.getModeName(*mode) + ", сложность " + catalog_.getDifficultyName(*difficulty));
	dialogView_.renderDifficultySummary(settings);
	gameController_.play(std::move(session));
}

void Application::loadGame(){
	dialogView_.renderSaveNamePrompt();
	std::optional<std::string> saveName = input_.readLine();
	if(!saveName){
		return;
	}
	std::unique_ptr<GameSession> session = saveManager_.load(*saveName);
	if(session != nullptr){
		gameController_.play(std::move(session));
	}
}

std::optional<GameMode> Application::chooseMode() const{
	dialogView_.renderModeMenu();
	std::optional<int> choice = choiceDialog_.choose(ModeOptionCount);
	if(!choice){
		return std::nullopt;
	}
	return static_cast<GameMode>(*choice - 1);
}

std::optional<Difficulty> Application::chooseDifficulty() const{
	dialogView_.renderDifficultyMenu();
	std::optional<int> choice = choiceDialog_.choose(DifficultyOptionCount);
	if(!choice){
		return std::nullopt;
	}
	return static_cast<Difficulty>(*choice - 1);
}
