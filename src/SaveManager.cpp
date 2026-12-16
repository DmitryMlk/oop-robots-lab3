#include "SaveManager.h"

#include <iomanip>
#include <cctype>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <utility>

#include "SaveFormat.h"

SaveManager::SaveManager(const GameSessionFactory& sessionFactory, const GameReporter& reporter, std::string directory)
	: sessionFactory_(sessionFactory), reporter_(reporter), directory_(std::move(directory)){}

bool SaveManager::save(const GameSession& session, const std::string& saveName) const{
	try{
		std::string path = resolvePath(saveName);
		if(session.getPhase() != GamePhase::PlayerTurn){
			throw std::logic_error("сохраниться можно только когда игрок может выполнять действия");
		}
		std::string content = writer_.write(session.createSnapshot());
		content += std::string(SaveFormat::ChecksumKeyword) + " " + computeChecksum(content) + "\n";
		writeAtomically(path, content);
		reporter_.reportProgramInfo("Игра сохранена в файл " + path);
		return true;
	} catch(const std::exception& error){
		reporter_.reportProgramError(std::string("Не удалось сохранить игру: ") + error.what());
		return false;
	}
}

std::unique_ptr<GameSession> SaveManager::load(const std::string& saveName) const{
	reporter_.reportProgramInfo("Попытка загрузки сохранения «" + (saveName.empty() ? DefaultSaveName : saveName) + "»");
	try{
		std::string path = resolvePath(saveName);
		std::unique_ptr<GameSession> session = sessionFactory_.restoreGame(reader_.read(readVerifiedContent(path)));
		reporter_.reportProgramInfo("Игра загружена из файла " + path);
		return session;
	} catch(const std::exception& error){
		reporter_.reportProgramError(std::string("Не удалось загрузить игру: ") + error.what() + ". Состояние программы не изменено");
		return nullptr;
	}
}

std::string SaveManager::resolvePath(const std::string& saveName) const{
	std::string name = saveName.empty() ? DefaultSaveName : saveName;
	if(name.size() > MaxSaveNameLength){
		throw std::invalid_argument("имя сохранения слишком длинное");
	}
	for(char symbol : name){
		if(!std::isalnum(static_cast<unsigned char>(symbol)) && symbol != '_' && symbol != '-'){
			throw std::invalid_argument("имя сохранения может содержать только латинские буквы, цифры, _ и -");
		}
	}
	return directory_ + "/" + name + SaveFormat::FileExtension;
}

std::string SaveManager::readVerifiedContent(const std::string& path) const{
	std::ifstream file(path, std::ios::binary);
	if(!file){
		throw std::runtime_error("файл сохранения " + path + " не найден");
	}
	std::ostringstream buffer;
	buffer << file.rdbuf();
	std::string content = buffer.str();

	std::string checksumPrefix = std::string(SaveFormat::ChecksumKeyword) + " ";
	std::size_t checksumStart = content.rfind(checksumPrefix);
	if(checksumStart == std::string::npos || (checksumStart != 0 && content[checksumStart - 1] != '\n')){
		throw std::runtime_error("в файле нет контрольной суммы");
	}
	std::string body = content.substr(0, checksumStart);
	std::istringstream checksumLine(content.substr(checksumStart + checksumPrefix.size()));
	std::string storedChecksum;
	std::string rest;
	checksumLine >> storedChecksum;
	if(storedChecksum != computeChecksum(body) || (checksumLine >> rest)){
		throw std::runtime_error("контрольная сумма не совпадает, файл повреждён или изменён");
	}
	return body;
}

void SaveManager::writeAtomically(const std::string& path, const std::string& content) const{
	std::filesystem::create_directories(directory_);
	std::string temporaryPath = path + ".tmp";
	{
		std::ofstream file(temporaryPath, std::ios::binary | std::ios::trunc);
		if(!file || !(file << content)){
			throw std::runtime_error("не удалось записать файл " + temporaryPath);
		}
	}
	std::filesystem::rename(temporaryPath, path);
}

std::string SaveManager::computeChecksum(const std::string& text) const{
	std::uint32_t hash = ChecksumOffsetBasis;
	for(unsigned char symbol : text){
		hash ^= symbol;
		hash *= ChecksumPrime;
	}
	std::ostringstream stream;
	stream << std::hex << std::setw(8) << std::setfill('0') << hash;
	return stream.str();
}
