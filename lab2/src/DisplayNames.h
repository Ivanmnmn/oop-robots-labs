#ifndef DISPLAY_NAMES_H_
#define DISPLAY_NAMES_H_

#include <string>

#include "AbilityType.h"
#include "ItemType.h"
#include "StatusType.h"
#include "ViewMode.h"

// Названия игровых сущностей для вывода игроку. Игровые классы хранят
// только типы, а текст живёт в системе отображения.
class DisplayNames {
 public:
	std::string GetAbilityName(AbilityType type) const;
	std::string GetStatusName(StatusType type) const;
	std::string GetItemName(ItemType type) const;
	std::string GetViewModeName(ViewMode mode) const;
};

#endif  // DISPLAY_NAMES_H_
