#ifndef ROBOT_GAME_CONTROLLER_GAME_H
#define ROBOT_GAME_CONTROLLER_GAME_H

#include <memory>
#include <string>

#include "ChoiceDialog.h"
#include "Command.h"
#include "DialogView.h"
#include "GameRenderer.h"
#include "GameReporter.h"
#include "GameSession.h"
#include "InputConsole.h"
#include "KeyBindings.h"
#include "MessageLog.h"
#include "SaveManager.h"
#include "SettingsManager.h"
#include "TextCatalog.h"

class ControllerGame{
public:
	ControllerGame(const InputConsole& input, const ChoiceDialog& choiceDialog, const DialogView& dialogView, const SettingsManager& settings, MessageLog& messageLog, const SaveManager& saveManager, const GameReporter& reporter, const KeyBindings& bindings);

	void play(std::unique_ptr<GameSession> session);

private:
	void executeCommand(const Command& command);
	void saveGame(const std::string& saveName);
	void loadGame(const std::string& saveName);
	void switchRenderMode();
	void quitToMenu();
	RenderMode getNextRenderMode() const;
	void processPlayerTurn();
	void processRewardChoice();
	void finishGame();
	void renderScreen();

	const InputConsole& input_;
	const ChoiceDialog& choiceDialog_;
	const DialogView& dialogView_;
	const SettingsManager& settings_;
	MessageLog& messageLog_;
	const SaveManager& saveManager_;
	const GameReporter& reporter_;
	const KeyBindings& bindings_;
	RenderMode renderMode_;
	TextCatalog catalog_;
	std::unique_ptr<GameSession> session_;
	bool quitRequested_;
};

#endif
