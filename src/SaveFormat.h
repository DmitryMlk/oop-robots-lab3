#ifndef ROBOT_GAME_SAVE_FORMAT_H
#define ROBOT_GAME_SAVE_FORMAT_H

class SaveFormat{
public:
	static constexpr const char* Signature = "ROBOT_GAME_SAVE";
	static constexpr int Version = 1;
	static constexpr const char* ChecksumKeyword = "CHECKSUM";
	static constexpr const char* FileExtension = ".sav";
};

#endif
