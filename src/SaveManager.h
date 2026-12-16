#ifndef ROBOT_GAME_SAVE_MANAGER_H
#define ROBOT_GAME_SAVE_MANAGER_H

#include <cstdint>
#include <memory>
#include <string>

#include "GameReporter.h"
#include "GameSession.h"
#include "GameSessionFactory.h"
#include "SaveFileReader.h"
#include "SaveFileWriter.h"

class SaveManager{
public:
	SaveManager(const GameSessionFactory& sessionFactory, const GameReporter& reporter, std::string directory);

	bool save(const GameSession& session, const std::string& saveName) const;
	std::unique_ptr<GameSession> load(const std::string& saveName) const;

private:
	std::string resolvePath(const std::string& saveName) const;
	std::string readVerifiedContent(const std::string& path) const;
	void writeAtomically(const std::string& path, const std::string& content) const;
	std::string computeChecksum(const std::string& text) const;

	static constexpr const char* DefaultSaveName = "quicksave";
	static constexpr std::size_t MaxSaveNameLength = 32;
	static constexpr std::uint32_t ChecksumOffsetBasis = 2166136261u;
	static constexpr std::uint32_t ChecksumPrime = 16777619u;

	const GameSessionFactory& sessionFactory_;
	const GameReporter& reporter_;
	std::string directory_;
	SaveFileWriter writer_;
	SaveFileReader reader_;
};

#endif
