#ifndef ROBOT_GAME_SETTINGS_MANAGER_H
#define ROBOT_GAME_SETTINGS_MANAGER_H

#include <memory>
#include <string>

#include "ChoiceDialog.h"
#include "DialogView.h"
#include "EventBus.h"
#include "EventListener.h"
#include "GameRenderer.h"
#include "GameReporter.h"
#include "LogLevelFilter.h"

class SettingsManager{
public:
	SettingsManager(EventBus& eventBus, const GameReporter& reporter, const ChoiceDialog& choiceDialog, const DialogView& view, std::string themePath, std::string logDirectory);
	~SettingsManager();
	SettingsManager(const SettingsManager&) = delete;
	SettingsManager& operator=(const SettingsManager&) = delete;

	void open();
	const GameRenderer& getRenderer() const;

private:
	void applyOption(int option);
	void switchVisualization();
	void switchLogFileMode();
	void editLogLevels();
	void rebuildRenderer();
	void rebuildLogger();

	static constexpr int SettingsOptionCount = 4;

	EventBus& eventBus_;
	const GameReporter& reporter_;
	const ChoiceDialog& choiceDialog_;
	const DialogView& view_;
	std::string themePath_;
	std::string logDirectory_;
	VisualizationKind visualization_;
	LogFileMode logFileMode_;
	LogLevelFilter logFilter_;
	std::unique_ptr<GameRenderer> renderer_;
	std::unique_ptr<EventListener> logger_;
};

#endif
