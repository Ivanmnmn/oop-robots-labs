#ifndef FILE_STYLE_H_
#define FILE_STYLE_H_

#include <array>
#include <string>

#include "CellStyleTable.h"
#include "ConsoleColors.h"

// Визуализация, настраиваемая через файл: для каждого вида клетки задаются
// символ и цвет в каждом из 4 режимов
class FileStyle : public CellStyleTable {
 public:
	static constexpr const char* kStylePath = "style.txt";

	FileStyle();

	bool HasWarning() const;
	const std::string& GetWarning() const;

 private:
	static constexpr std::array<const char*, kKindCount> kKindNames = {
		"hidden", "floor", "rough", "wall", "factory", "player", "enemy", "status"};

	void Load(const std::string& path);
	void ReadLine(const std::string& line, std::array<bool, kKindCount>& is_defined);
	CellKind FindKind(const std::string& name) const;

	ConsoleColors palette_;
	std::string warning_;
};

#endif  // FILE_STYLE_H_
