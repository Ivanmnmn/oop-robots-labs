#include "LogFilter.h"

LogFilter::LogFilter() {
	is_enabled_.fill(true);
}

bool LogFilter::IsEnabled(EventCategory category) const {
	return is_enabled_.at(static_cast<std::size_t>(category));
}

void LogFilter::Toggle(EventCategory category) {
	bool& is_enabled = is_enabled_.at(static_cast<std::size_t>(category));
	is_enabled = !is_enabled;
}

std::string LogFilter::GetCategoryName(EventCategory category) const {
	return kCategoryNames.at(static_cast<std::size_t>(category));
}
