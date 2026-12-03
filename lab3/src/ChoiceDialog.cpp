#include "ChoiceDialog.h"

ChoiceDialog::ChoiceDialog(CommandSource& input, GameObserver& observer)
	: input_(input), observer_(observer) {}

std::optional<int> ChoiceDialog::Ask(const std::string& title,
									 const std::vector<std::string>& options) {
	int option_count = static_cast<int>(options.size());
	std::optional<int> choice;
	while (!choice.has_value() && !input_.IsClosed()) {
		observer_.OnChoiceRequested(title, options);
		std::optional<int> number = input_.ReadNumber();
		if (number.has_value() && *number >= 1 && *number <= option_count) {
			choice = *number - 1;
		} else if (!input_.IsClosed()) {
			observer_.OnEvent(GameEvent(EventCategory::kGameError,
										"Нет такого варианта, попробуйте ещё раз"));
		}
	}
	return choice;
}
