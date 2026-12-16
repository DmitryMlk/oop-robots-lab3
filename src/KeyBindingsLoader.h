#ifndef ROBOT_GAME_KEY_BINDINGS_LOADER_H
#define ROBOT_GAME_KEY_BINDINGS_LOADER_H

#include <array>
#include <istream>
#include <map>
#include <optional>
#include <string>
#include <utility>

#include "GameReporter.h"
#include "KeyBindings.h"
#include "NameTable.h"

class KeyBindingsLoader{
public:
	explicit KeyBindingsLoader(const GameReporter& reporter);

	KeyBindings load(const std::string& path) const;

private:
	std::map<PlayerCommand, char> parse(std::istream& input) const;

	static constexpr NameTable<PlayerCommand, KeyBindings::CommandCount> CommandNames{
		std::array<std::pair<const char*, PlayerCommand>, KeyBindings::CommandCount>{{
		{"move_up", PlayerCommand::MoveUp},
		{"move_down", PlayerCommand::MoveDown},
		{"move_left", PlayerCommand::MoveLeft},
		{"move_right", PlayerCommand::MoveRight},
		{"use_ability", PlayerCommand::UseAbility},
		{"use_item", PlayerCommand::UseItem},
		{"end_turn", PlayerCommand::EndTurn},
		{"switch_render_mode", PlayerCommand::SwitchRenderMode},
		{"save", PlayerCommand::Save},
		{"load", PlayerCommand::Load},
		{"quit_to_menu", PlayerCommand::QuitToMenu}}}};

	const GameReporter& reporter_;
};

#endif
