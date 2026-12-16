#include "TextCatalog.h"

std::string TextCatalog::getDifficultyName(Difficulty difficulty) const{
	switch(difficulty){
		case Difficulty::Easy: return "лёгкая";
		case Difficulty::Normal: return "средняя";
		case Difficulty::Hard: return "сложная";
		case Difficulty::Nightmare: return "кошмар";
	}
	return "";
}

std::string TextCatalog::getModifierDescription(GameModifier modifier) const{
	switch(modifier){
		case GameModifier::SingleAbilityPerTurn: return "за ход можно применить только одну способность один раз";
		case GameModifier::RandomStatusEachTurn: return "каждый ход на игрока накладывается случайный статус";
		case GameModifier::StatusesPersistBetweenLevels: return "статусы не снимаются при переходе на следующий уровень";
		case GameModifier::NoAbilityUpgrades: return "способности нельзя улучшать при повышении ранга";
	}
	return "";
}

std::string TextCatalog::getModeName(GameMode mode) const{
	switch(mode){
		case GameMode::Fixed: return "фиксированные уровни";
		case GameMode::Random: return "случайные уровни";
		case GameMode::Endless: return "бесконечный режим";
	}
	return "";
}

std::string TextCatalog::getRenderModeName(RenderMode mode) const{
	switch(mode){
		case RenderMode::Standard: return "стандартный";
		case RenderMode::HighlightEnemies: return "подсветка врагов";
		case RenderMode::HighlightImpassable: return "подсветка непроходимых клеток";
		case RenderMode::HighlightStatusCells: return "подсветка клеток со статусами";
	}
	return "";
}

std::string TextCatalog::getCommandDescription(PlayerCommand command) const{
	switch(command){
		case PlayerCommand::MoveUp: return "шаг вверх";
		case PlayerCommand::MoveDown: return "шаг вниз";
		case PlayerCommand::MoveLeft: return "шаг влево";
		case PlayerCommand::MoveRight: return "шаг вправо";
		case PlayerCommand::UseAbility: return "способность: <клавиша> <номер> [x y]";
		case PlayerCommand::UseItem: return "предмет: <клавиша> <номер>";
		case PlayerCommand::EndTurn: return "закончить ход";
		case PlayerCommand::SwitchRenderMode: return "сменить режим отображения";
		case PlayerCommand::Save: return "сохранить: <клавиша> [имя]";
		case PlayerCommand::Load: return "загрузить: <клавиша> [имя]";
		case PlayerCommand::QuitToMenu: return "выйти в меню";
	}
	return "";
}

std::string TextCatalog::getLogLevelName(LogLevel level) const{
	switch(level){
		case LogLevel::ProgramInfo: return "информация о программе";
		case LogLevel::GameInfo: return "информация об игре";
		case LogLevel::ProgramError: return "ошибки программы";
		case LogLevel::GameError: return "ошибки в игре";
	}
	return "";
}

std::string TextCatalog::getEntityName(VisualEntity entity) const{
	switch(entity){
		case VisualEntity::Player: return "игрок";
		case VisualEntity::Enemy: return "враг";
		case VisualEntity::Wall: return "стена";
		case VisualEntity::Plain: return "равнина (1 очко хода)";
		case VisualEntity::Rough: return "кочки (2)";
		case VisualEntity::Mountain: return "горы (3)";
		case VisualEntity::StatusCell: return "клетка с 1 статусом";
		case VisualEntity::DoubleStatusCell: return "клетка с 2 статусами";
	}
	return "";
}
