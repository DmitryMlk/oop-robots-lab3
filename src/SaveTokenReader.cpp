#include "SaveTokenReader.h"

#include <cstddef>
#include <stdexcept>

SaveTokenReader::SaveTokenReader(const std::string& text) : stream_(text){}

void SaveTokenReader::expectKeyword(const std::string& keyword){
	if(readToken(keyword) != keyword){
		throw std::runtime_error("ожидалось поле " + keyword);
	}
}

int SaveTokenReader::readInt(int minimum, int maximum, const std::string& description){
	std::string token = readToken(description);
	std::size_t parsedLength = 0;
	int value = 0;
	try{
		value = std::stoi(token, &parsedLength);
	} catch(const std::exception&){
		throw std::runtime_error("значение «" + description + "» не является числом");
	}
	if(parsedLength != token.size()){
		throw std::runtime_error("значение «" + description + "» не является числом");
	}
	if(value < minimum || value > maximum){
		throw std::runtime_error("значение «" + description + "» вне допустимого диапазона");
	}
	return value;
}

void SaveTokenReader::expectEnd(){
	std::string extra;
	if(stream_ >> extra){
		throw std::runtime_error("лишние данные в конце сохранения");
	}
}

std::string SaveTokenReader::readToken(const std::string& description){
	std::string token;
	if(!(stream_ >> token)){
		throw std::runtime_error("сохранение обрывается, не найдено «" + description + "»");
	}
	return token;
}
