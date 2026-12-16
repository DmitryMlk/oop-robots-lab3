#ifndef ROBOT_GAME_CHOICE_DIALOG_H
#define ROBOT_GAME_CHOICE_DIALOG_H

#include <optional>

#include "DialogView.h"
#include "InputConsole.h"

class ChoiceDialog{
public:
	ChoiceDialog(const InputConsole& input, const DialogView& view);

	std::optional<int> choose(int optionCount) const;

private:
	const InputConsole& input_;
	const DialogView& view_;
};

#endif
