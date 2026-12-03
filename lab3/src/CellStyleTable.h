#ifndef CELL_STYLE_TABLE_H_
#define CELL_STYLE_TABLE_H_

#include <array>
#include <string>

#include "CellStyle.h"
#include "ConsoleColors.h"

// Стиль в виде таблицы: символ для каждого вида клетки и цвет для каждой пары
// (вид клетки, режим)
class CellStyleTable : public CellStyle {
 public:
	static constexpr int kKindCount = static_cast<int>(CellKind::kCount);
	static constexpr int kModeCount = 4;

	char GetSymbol(CellKind kind) const override;
	std::string GetColor(CellKind kind, ViewMode mode) const override;

 protected:
	CellStyleTable();

	// Символы и подсветка стандартной визуализации (как в ЛР2)
	void FillStandard();
	void SetSymbol(CellKind kind, char symbol);
	void SetColor(CellKind kind, ViewMode mode, const std::string& color_code);

 private:
	ConsoleColors palette_;
	std::array<char, kKindCount> symbols_;
	std::array<std::array<std::string, kModeCount>, kKindCount> colors_;
};

#endif  // CELL_STYLE_TABLE_H_
