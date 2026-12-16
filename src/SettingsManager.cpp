#include "SettingsManager.h"

#include <optional>
#include <utility>

#include "FileLogger.h"
#include "FileTheme.h"
#include "RendererConsole.h"
#include "SeparateFilesLayout.h"
#include "SingleFileLayout.h"
#include "StandardTheme.h"

SettingsManager::SettingsManager(EventBus& eventBus, const GameReporter& reporter, const ChoiceDialog& choiceDialog, const DialogView& view, std::string themePath, std::string logDirectory)
	: eventBus_(eventBus),
	reporter_(reporter),
	choiceDialog_(choiceDialog),
	view_(view),
	themePath_(std::move(themePath)),
	logDirectory_(std::move(logDirectory)),
	visualization_(VisualizationKind::Standard),
	logFileMode_(LogFileMode::SingleFile){
	rebuildLogger();
	rebuildRenderer();
}

SettingsManager::~SettingsManager(){
	if(logger_ != nullptr){
		eventBus_.unsubscribe(*logger_);
	}
}

void SettingsManager::open(){
	bool isOpen = true;
	while(isOpen){
		view_.renderSettingsMenu(visualization_, logFileMode_);
		std::optional<int> choice = choiceDialog_.choose(SettingsOptionCount);
		isOpen = choice && *choice != SettingsOptionCount;
		if(isOpen){
			applyOption(*choice);
		}
	}
}

void SettingsManager::applyOption(int option){
	switch(option){
		case 1:
			switchVisualization();
			break;
		case 2:
			switchLogFileMode();
			break;
		default:
			editLogLevels();
			break;
	}
}

const GameRenderer& SettingsManager::getRenderer() const{
	return *renderer_;
}

void SettingsManager::switchVisualization(){
	visualization_ = visualization_ == VisualizationKind::Standard ? VisualizationKind::FromFile : VisualizationKind::Standard;
	rebuildRenderer();
}

void SettingsManager::switchLogFileMode(){
	logFileMode_ = logFileMode_ == LogFileMode::SingleFile ? LogFileMode::SeparateFiles : LogFileMode::SingleFile;
	rebuildLogger();
}

void SettingsManager::editLogLevels(){
	int backOption = static_cast<int>(logFilter_.getAllLevels().size()) + 1;
	bool isOpen = true;
	while(isOpen){
		view_.renderLogLevelsMenu(logFilter_);
		std::optional<int> choice = choiceDialog_.choose(backOption);
		isOpen = choice && *choice != backOption;
		if(isOpen){
			logFilter_.toggle(logFilter_.getAllLevels()[static_cast<std::size_t>(*choice - 1)]);
		}
	}
}

void SettingsManager::rebuildRenderer(){
	if(visualization_ == VisualizationKind::Standard){
		renderer_ = std::make_unique<RendererConsole<StandardTheme>>(StandardTheme());
		reporter_.reportProgramInfo("Выбрана стандартная визуализация");
	} else{
		renderer_ = std::make_unique<RendererConsole<FileTheme>>(FileTheme(themePath_, reporter_));
	}
}

void SettingsManager::rebuildLogger(){
	if(logger_ != nullptr){
		eventBus_.unsubscribe(*logger_);
	}
	if(logFileMode_ == LogFileMode::SingleFile){
		logger_ = std::make_unique<FileLogger<SingleFileLayout>>(SingleFileLayout(logDirectory_), logFilter_);
	} else{
		logger_ = std::make_unique<FileLogger<SeparateFilesLayout>>(SeparateFilesLayout(logDirectory_), logFilter_);
	}
	eventBus_.subscribe(*logger_);
	reporter_.reportProgramInfo(logFileMode_ == LogFileMode::SingleFile ? "Логи пишутся в один файл" : "Информация и ошибки пишутся в разные файлы");
}
