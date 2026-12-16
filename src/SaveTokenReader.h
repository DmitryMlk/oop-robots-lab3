#ifndef ROBOT_GAME_SAVE_TOKEN_READER_H
#define ROBOT_GAME_SAVE_TOKEN_READER_H

#include <sstream>
#include <string>

class SaveTokenReader{
public:
	explicit SaveTokenReader(const std::string& text);

	void expectKeyword(const std::string& keyword);
	int readInt(int minimum, int maximum, const std::string& description);
	void expectEnd();

private:
	std::string readToken(const std::string& description);

	std::istringstream stream_;
};

#endif
