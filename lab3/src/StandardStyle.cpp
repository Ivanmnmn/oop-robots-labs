#include "StandardStyle.h"

StandardStyle::StandardStyle() {
	FillStandard();
}

bool StandardStyle::HasWarning() const {
	return false;
}

const std::string& StandardStyle::GetWarning() const {
	return warning_;
}
