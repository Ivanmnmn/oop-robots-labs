#ifndef APPLICATION_LAUNCHER_H_
#define APPLICATION_LAUNCHER_H_

#include <iostream>

#include "EventBroadcaster.h"
#include "EventLogger.h"
#include "GameApplication.h"
#include "KeyBindingsFile.h"
#include "KeyboardInput.h"
#include "LogFilter.h"
#include "StyledConsoleView.h"

// Собирает программу из выбранных частей
template <typename Style, typename LogSink>
class ApplicationLauncher {
 public:
	static constexpr const char* kControlsPath = "controls.txt";

	ApplicationLauncher()
		: controls_file_(kControlsPath),
		  input_(std::cin, controls_file_.GetBindings()),
		  styled_view_(std::cout),
		  logger_(log_filter_),
		  broadcaster_(styled_view_.GetView()),
		  application_(input_, broadcaster_, log_filter_) {
		broadcaster_.AddListener(logger_);
		styled_view_.GetView().SetControlsHint(
			controls_file_.GetBindings().Describe());
	}

	void Run() {
		if (controls_file_.HasWarning()) {
			broadcaster_.OnEvent(
				GameEvent(EventCategory::kProgramError, controls_file_.GetWarning()));
		}
		if (styled_view_.HasStyleWarning()) {
			broadcaster_.OnEvent(GameEvent(EventCategory::kProgramError,
										   styled_view_.GetStyleWarning()));
		}
		application_.Run();
	}

 private:
	KeyBindingsFile controls_file_;
	KeyboardInput input_;
	StyledConsoleView<Style> styled_view_;
	LogFilter log_filter_;
	EventLogger<LogSink> logger_;
	EventBroadcaster broadcaster_;
	GameApplication application_;
};

#endif  // APPLICATION_LAUNCHER_H_
