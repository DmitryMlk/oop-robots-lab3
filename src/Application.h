#ifndef ROBOT_GAME_APPLICATION_H
#define ROBOT_GAME_APPLICATION_H

#include <optional>
#include <random>

#include "ChoiceDialog.h"
#include "ControllerGame.h"
#include "DialogView.h"
#include "DifficultySettings.h"
#include "EventBus.h"
#include "GameMode.h"
#include "GameReporter.h"
#include "GameSessionFactory.h"
#include "InputConsole.h"
#include "KeyBindings.h"
#include "KeyBindingsLoader.h"
#include "MessageLog.h"
#include "SaveManager.h"
#include "SettingsManager.h"
#include "TextCatalog.h"

class Application{
public:
	Application();

	void run();

private:
	bool processMainMenuChoice(int choice);
	void startNewGame();
	void loadGame();
	std::optional<GameMode> chooseMode() const;
	std::optional<Difficulty> chooseDifficulty() const;

	static constexpr const char* ControlsPath = "config/controls.cfg";
	static constexpr const char* ThemePath = "config/theme.cfg";
	static constexpr const char* FixedLevelsPath = "levels/fixed_levels.txt";
	static constexpr const char* SavesDirectory = "saves";
	static constexpr const char* LogsDirectory = "logs";
	static constexpr int MainMenuOptionCount = 4;
	static constexpr int ModeOptionCount = 3;
	static constexpr int DifficultyOptionCount = 4;

	EventBus eventBus_;
	GameReporter reporter_;
	MessageLog messageLog_;
	KeyBindings keyBindings_;
	InputConsole input_;
	DialogView dialogView_;
	ChoiceDialog choiceDialog_;
	SettingsManager settings_;
	GameSessionFactory sessionFactory_;
	SaveManager saveManager_;
	std::mt19937 randomEngine_;
	ControllerGame gameController_;
	TextCatalog catalog_;
};

#endif
