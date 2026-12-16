#ifndef ROBOT_GAME_KEY_BINDINGS_H
#define ROBOT_GAME_KEY_BINDINGS_H

#include <array>
#include <cstddef>
#include <map>
#include <optional>

enum class PlayerCommand{
	MoveUp,
	MoveDown,
	MoveLeft,
	MoveRight,
	UseAbility,
	UseItem,
	EndTurn,
	SwitchRenderMode,
	Save,
	Load,
	QuitToMenu
};

class KeyBindings{
public:
	static constexpr std::size_t CommandCount = 11;

	KeyBindings();
	explicit KeyBindings(const std::map<PlayerCommand, char>& keys);

	std::optional<PlayerCommand> findCommand(char key) const;
	char getKey(PlayerCommand command) const;
	const std::array<PlayerCommand, CommandCount>& getAllCommands() const;

private:
	char normalize(char key) const;

	static constexpr std::array<PlayerCommand, CommandCount> AllCommands{
		PlayerCommand::MoveUp, PlayerCommand::MoveDown, PlayerCommand::MoveLeft, PlayerCommand::MoveRight,
		PlayerCommand::UseAbility, PlayerCommand::UseItem, PlayerCommand::EndTurn, PlayerCommand::SwitchRenderMode,
		PlayerCommand::Save, PlayerCommand::Load, PlayerCommand::QuitToMenu};
	static constexpr std::array<char, CommandCount> DefaultKeys{'w', 's', 'a', 'd', 'f', 'i', 'e', 'v', 'p', 'l', 'q'};

	std::map<PlayerCommand, char> keys_;
};

#endif
