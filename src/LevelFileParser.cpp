#include "LevelFileParser.h"

#include <fstream>
#include <optional>
#include <sstream>
#include <stdexcept>

std::vector<LevelLayout> LevelFileParser::parse(const std::string& path){
	std::ifstream file(path);
	if(!file){
		throw std::runtime_error("файл уровней не найден: " + path);
	}

	std::vector<LevelLayout> layouts;
	std::vector<std::string> rows;
	std::optional<int> enemyRank;
	int firstRowLine = 0;
	int lineNumber = 0;
	std::string line;
	while(std::getline(file, line)){
		++lineNumber;
		if(!line.empty() && line.back() == '\r'){
			line.pop_back();
		}
		if(!enemyRank){
			if(line.empty() || line.front() == CommentSymbol){
				continue;
			}
			enemyRank = readEnemyRank(line, lineNumber);
			rows.clear();
			firstRowLine = lineNumber + 1;
		} else if(line == "END"){
			layouts.push_back(buildLayout(rows, *enemyRank, firstRowLine));
			enemyRank.reset();
		} else{
			rows.push_back(line);
		}
	}
	if(enemyRank){
		throw std::runtime_error("последний уровень не закрыт строкой END");
	}
	if(layouts.empty()){
		throw std::runtime_error("в файле нет ни одного уровня");
	}
	return layouts;
}

int LevelFileParser::readEnemyRank(const std::string& header, int lineNumber) const{
	std::istringstream stream(header);
	std::string keyword;
	int rank = 0;
	std::string rest;
	if(!(stream >> keyword >> rank) || keyword != "LEVEL" || (stream >> rest)){
		throw std::runtime_error(describeLine(lineNumber) + "ожидалось «LEVEL <ранг врагов>»");
	}
	if(rank < 1){
		throw std::runtime_error(describeLine(lineNumber) + "ранг врагов должен быть положительным");
	}
	return rank;
}

LevelLayout LevelFileParser::buildLayout(const std::vector<std::string>& rows, int enemyRank, int firstLineNumber){
	if(rows.empty()){
		throw std::runtime_error(describeLine(firstLineNumber) + "у уровня нет карты");
	}
	int width = static_cast<int>(rows.front().size());
	int height = static_cast<int>(rows.size());
	PlayingField field = createField(width, height, firstLineNumber);

	std::optional<Position> playerStart;
	std::vector<EnemySpawn> enemies;
	for(int y = 0; y < height; ++y){
		int lineNumber = firstLineNumber + y;
		if(static_cast<int>(rows[y].size()) != width){
			throw std::runtime_error(describeLine(lineNumber) + "строки карты должны быть одинаковой длины");
		}
		for(int x = 0; x < width; ++x){
			char symbol = rows[y][x];
			Position position(x, y);
			if(symbol == PlayerSymbol){
				if(playerStart){
					throw std::runtime_error(describeLine(lineNumber) + "на карте может быть только один игрок");
				}
				playerStart = position;
			} else if(symbol == EnemySymbol){
				enemies.push_back(EnemySpawn{position, enemyRank});
			}
			field.setCell(position, createCell(symbol, lineNumber));
		}
	}
	if(!playerStart){
		throw std::runtime_error(describeLine(firstLineNumber) + "на карте нет игрока");
	}
	try{
		return LevelLayout(field, *playerStart, enemies);
	} catch(const std::invalid_argument& error){
		throw std::runtime_error(describeLine(firstLineNumber) + error.what());
	}
}

PlayingField LevelFileParser::createField(int width, int height, int lineNumber) const{
	try{
		return PlayingField(width, height);
	} catch(const std::invalid_argument& error){
		throw std::runtime_error(describeLine(lineNumber) + error.what());
	}
}

FieldCell LevelFileParser::createCell(char symbol, int lineNumber){
	switch(symbol){
		case WallSymbol:
			return FieldCell(false, FieldCell::MinMovementCost);
		case RoughSymbol:
			return FieldCell(true, RoughMovementCost);
		case MountainSymbol:
			return FieldCell(true, FieldCell::MaxMovementCost);
		case PlainSymbol:
		case PlayerSymbol:
		case EnemySymbol:
			return FieldCell();
		default:
			break;
	}
	std::optional<StatusKind> statusKind = findCellStatus(symbol);
	if(!statusKind){
		throw std::runtime_error(describeLine(lineNumber) + "неизвестный символ карты «" + std::string(1, symbol) + "»");
	}
	FieldCell cell;
	cell.addStatus(statusGenerator_.createStatus(*statusKind));
	return cell;
}

std::optional<StatusKind> LevelFileParser::findCellStatus(char symbol) const{
	switch(symbol){
		case 's': return StatusKind::Slow;
		case 'o': return StatusKind::Overload;
		case 'b': return StatusKind::Burning;
		case 'h': return StatusKind::Shield;
		case 'i': return StatusKind::ItemPickup;
		default: return std::nullopt;
	}
}

std::string LevelFileParser::describeLine(int lineNumber) const{
	return "строка " + std::to_string(lineNumber) + ": ";
}
