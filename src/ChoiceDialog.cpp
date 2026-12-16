#include "ChoiceDialog.h"

ChoiceDialog::ChoiceDialog(const InputConsole& input, const DialogView& view) : input_(input), view_(view){}

std::optional<int> ChoiceDialog::choose(int optionCount) const{
	std::optional<int> number;
	bool isChosen = false;
	while(!isChosen && !input_.isClosed()){
		view_.renderChoicePrompt();
		number = input_.readNumber();
		isChosen = number && *number >= 1 && *number <= optionCount;
		if(!isChosen && !input_.isClosed()){
			view_.renderInvalidChoice();
		}
	}
	return isChosen ? number : std::nullopt;
}
