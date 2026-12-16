#include "DialogView.h"

#include <iostream>

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

DialogView::DialogView(){
	configureConsole();
}

void DialogView::renderMainMenu() const{
	std::cout << "\n===== РОБОТЫ: главное меню =====\n"
			<< "1) Новая игра\n"
			<< "2) Загрузить игру\n"
			<< "3) Настройки визуализации и логирования\n"
			<< "4) Выход\n";
}

void DialogView::renderModeMenu() const{
	std::cout << "\nВыберите режим игры:\n"
			<< "1) Фиксированные уровни (из файла)\n"
			<< "2) Случайные уровни (3 уровня, каждый сложнее предыдущего)\n"
			<< "3) Бесконечный режим (до поражения)\n";
}

void DialogView::renderDifficultyMenu() const{
	std::cout << "\nВыберите сложность (влияет на силу врагов и число случайных модификаторов):\n"
			<< "1) Лёгкая (враги 70%, без модификаторов)\n"
			<< "2) Средняя (враги 100%, 1 модификатор)\n"
			<< "3) Сложная (враги 130%, 2 модификатора)\n"
			<< "4) Кошмар (враги 160%, 3 модификатора)\n";
}

void DialogView::renderSettingsMenu(VisualizationKind visualization, LogFileMode logFileMode) const{
	std::cout << "\n===== Настройки =====\n"
			<< "1) Визуализация: " << (visualization == VisualizationKind::Standard ? "стандартная" : "из файла config/theme.cfg") << '\n'
			<< "2) Файлы логов: " << (logFileMode == LogFileMode::SingleFile ? "один файл logs/game.log" : "logs/info.log и logs/errors.log") << '\n'
			<< "3) Уровни логирования\n"
			<< "4) Назад\n";
}

void DialogView::renderLogLevelsMenu(const LogLevelFilter& filter) const{
	std::cout << "\nУровни логирования (номер включает/выключает уровень):\n";
	int number = 1;
	for(LogLevel level : filter.getAllLevels()){
		std::cout << number++ << ") [" << (filter.isEnabled(level) ? 'x' : ' ') << "] " << catalog_.getLogLevelName(level) << '\n';
	}
	std::cout << number << ") Назад\n";
}

void DialogView::renderDifficultySummary(const DifficultySettings& difficulty) const{
	std::cout << "\nСложность: " << catalog_.getDifficultyName(difficulty.getDifficulty())
			<< ", сила врагов " << difficulty.getEnemyStrengthPercent() << "%\n";
	if(difficulty.getModifiers().empty()){
		std::cout << "Модификаторов нет\n";
	}
	for(GameModifier modifier : difficulty.getModifiers()){
		std::cout << "Модификатор: " << catalog_.getModifierDescription(modifier) << '\n';
	}
}

void DialogView::renderControls(const KeyBindings& bindings) const{
	std::cout << "\nУправление (одна команда в строке):\n";
	for(PlayerCommand command : bindings.getAllCommands()){
		std::cout << "  " << bindings.getKey(command) << " - " << catalog_.getCommandDescription(command) << '\n';
	}
	std::cout << "Шаг на клетку с другим роботом - атака врага или лечение союзника.\n";
}

void DialogView::renderMessages(const std::vector<GameEvent>& messages) const{
	for(const GameEvent& message : messages){
		bool isError = message.getLevel() == LogLevel::ProgramError || message.getLevel() == LogLevel::GameError;
		std::cout << (isError ? "[!] " : " -  ") << message.getMessage() << '\n';
	}
}

void DialogView::renderRewards(const std::vector<RankReward>& rewards) const{
	std::cout << "\nВыберите награду за ранг (в начале игры - начальную способность):\n";
	for(std::size_t index = 0; index < rewards.size(); ++index){
		std::cout << "  " << index + 1 << ") " << (rewards[index].isUpgrade ? "Улучшить: " : "Получить: ")
				<< rewards[index].abilityName << '\n';
	}
}

void DialogView::renderGameOver(GamePhase phase) const{
	if(phase == GamePhase::Victory){
		std::cout << "\nПОБЕДА! Все уровни пройдены.\n";
	} else{
		std::cout << "\nПОРАЖЕНИЕ. Робот игрока уничтожен.\n";
	}
}

void DialogView::renderChoicePrompt() const{
	std::cout << "Введите номер: ";
}

void DialogView::renderInvalidChoice() const{
	std::cout << "Неверный выбор.\n";
}

void DialogView::renderSaveNamePrompt() const{
	std::cout << "Имя сохранения (Enter - quicksave): ";
}

void DialogView::renderCommandPrompt() const{
	std::cout << "Команда: ";
}

void DialogView::configureConsole() const{
#ifdef _WIN32
	SetConsoleOutputCP(CP_UTF8);
	SetConsoleCP(CP_UTF8);
	HANDLE outputHandle = GetStdHandle(STD_OUTPUT_HANDLE);
	DWORD consoleMode = 0;
	if(GetConsoleMode(outputHandle, &consoleMode)){
		SetConsoleMode(outputHandle, consoleMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
	}
#endif
}
