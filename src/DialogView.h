#ifndef ROBOT_GAME_DIALOG_VIEW_H
#define ROBOT_GAME_DIALOG_VIEW_H

#include <vector>

#include "DifficultySettings.h"
#include "GameEvent.h"
#include "GameRenderer.h"
#include "GameSession.h"
#include "KeyBindings.h"
#include "LogLevelFilter.h"
#include "RankReward.h"
#include "TextCatalog.h"

class DialogView{
public:
	DialogView();

	void renderMainMenu() const;
	void renderModeMenu() const;
	void renderDifficultyMenu() const;
	void renderSettingsMenu(VisualizationKind visualization, LogFileMode logFileMode) const;
	void renderLogLevelsMenu(const LogLevelFilter& filter) const;
	void renderDifficultySummary(const DifficultySettings& difficulty) const;
	void renderControls(const KeyBindings& bindings) const;
	void renderMessages(const std::vector<GameEvent>& messages) const;
	void renderRewards(const std::vector<RankReward>& rewards) const;
	void renderGameOver(GamePhase phase) const;
	void renderChoicePrompt() const;
	void renderInvalidChoice() const;
	void renderSaveNamePrompt() const;
	void renderCommandPrompt() const;

private:
	void configureConsole() const;

	TextCatalog catalog_;
};

#endif
