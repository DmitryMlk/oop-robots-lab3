#include "FileTheme.h"

#include <cctype>
#include <fstream>
#include <sstream>
#include <stdexcept>

FileTheme::FileTheme(const std::string& path, const GameReporter& reporter){
	std::ifstream file(path);
	if(!file){
		reporter.reportProgramError("Файл визуализации " + path + " не найден. Используется стандартная визуализация");
		return;
	}
	try{
		appearances_ = parse(file);
		reporter.reportProgramInfo("Визуализация загружена из файла " + path);
	} catch(const std::exception& error){
		reporter.reportProgramError("Файл визуализации " + path + " некорректен: " + error.what() + ". Используется стандартная визуализация");
	}
}

CellAppearance FileTheme::getAppearance(RenderMode mode, VisualEntity entity) const{
	auto iterator = appearances_.find(AppearanceKey{mode, entity});
	if(iterator == appearances_.end()){
		return fallbackTheme_.getAppearance(mode, entity);
	}
	return iterator->second;
}

std::map<FileTheme::AppearanceKey, CellAppearance> FileTheme::parse(std::istream& input) const{
	std::map<AppearanceKey, CellAppearance> appearances;
	std::string line;
	int lineNumber = 0;
	while(std::getline(input, line)){
		++lineNumber;
		std::istringstream stream(line);
		std::string modeName;
		if(!(stream >> modeName) || modeName.front() == '#'){
			continue;
		}
		std::string prefix = "строка " + std::to_string(lineNumber) + ": ";
		std::string entityName;
		std::string symbol;
		std::string colorName;
		std::string rest;
		if(!(stream >> entityName >> symbol >> colorName) || (stream >> rest)){
			throw std::invalid_argument(prefix + "ожидалось «режим сущность символ цвет»");
		}
		std::optional<RenderMode> mode = ModeNames.find(modeName);
		std::optional<VisualEntity> entity = EntityNames.find(entityName);
		std::optional<ConsoleColor> color = palette_.findColor(colorName);
		if(!mode || !entity || !color){
			throw std::invalid_argument(prefix + "неизвестный режим, сущность или цвет");
		}
		if(symbol.size() != 1 || !std::isgraph(static_cast<unsigned char>(symbol.front()))){
			throw std::invalid_argument(prefix + "символ должен быть одним видимым ASCII-символом");
		}
		if(!appearances.emplace(AppearanceKey{*mode, *entity}, CellAppearance{symbol.front(), *color}).second){
			throw std::invalid_argument(prefix + "оформление для этой сущности в этом режиме уже задано");
		}
	}
	return appearances;
}
