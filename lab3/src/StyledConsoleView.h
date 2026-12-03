#ifndef STYLED_CONSOLE_VIEW_H_
#define STYLED_CONSOLE_VIEW_H_

#include <ostream>
#include <string>

#include "ConsoleView.h"

// Консольная визуализация, стиль задаётся параметром шаблона
template <typename Style>
class StyledConsoleView {
 public:
	explicit StyledConsoleView(std::ostream& output)
		: style_(), view_(output, style_) {}

	StyledConsoleView(const StyledConsoleView&) = delete;
	StyledConsoleView& operator=(const StyledConsoleView&) = delete;

	ConsoleView& GetView() {
		return view_;
	}

	bool HasStyleWarning() const {
		return style_.HasWarning();
	}

	const std::string& GetStyleWarning() const {
		return style_.GetWarning();
	}

 private:
	// Стиль объявлен раньше визуализации: она хранит ссылку на него
	Style style_;
	ConsoleView view_;
};

#endif  // STYLED_CONSOLE_VIEW_H_
