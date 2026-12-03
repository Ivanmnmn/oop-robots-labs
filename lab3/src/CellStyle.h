#ifndef CELL_STYLE_H_
#define CELL_STYLE_H_

#include <string>

#include "CellKind.h"
#include "ViewMode.h"

// Как рисовать клетку: символ и цвет в каждом режиме отображения
class CellStyle {
 public:
	virtual ~CellStyle() = default;

	virtual char GetSymbol(CellKind kind) const = 0;
	// Готовая последовательность цвета для консоли, пустая - без цвета
	virtual std::string GetColor(CellKind kind, ViewMode mode) const = 0;
};

#endif  // CELL_STYLE_H_
