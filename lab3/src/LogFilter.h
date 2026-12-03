#ifndef LOG_FILTER_H_
#define LOG_FILTER_H_

#include <array>
#include <string>

#include "EventCategory.h"

// Какие уровни логирования включены
class LogFilter {
 public:
	static constexpr int kCategoryCount = 4;

	// По умолчанию включены все уровни
	LogFilter();

	bool IsEnabled(EventCategory category) const;
	void Toggle(EventCategory category);
	std::string GetCategoryName(EventCategory category) const;

 private:
	static constexpr std::array<const char*, kCategoryCount> kCategoryNames = {
		"информация о программе", "информация об игре", "ошибки программы",
		"ошибки в игре"};

	std::array<bool, kCategoryCount> is_enabled_;
};

#endif  // LOG_FILTER_H_
