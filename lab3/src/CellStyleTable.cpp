#include "CellStyleTable.h"

#include <cctype>
#include <stdexcept>

CellStyleTable::CellStyleTable() : symbols_(), colors_() {
	symbols_.fill('?');
}

char CellStyleTable::GetSymbol(CellKind kind) const {
	return symbols_.at(static_cast<std::size_t>(kind));
}

std::string CellStyleTable::GetColor(CellKind kind, ViewMode mode) const {
	return colors_.at(static_cast<std::size_t>(kind))
		.at(static_cast<std::size_t>(mode));
}

void CellStyleTable::SetSymbol(CellKind kind, char symbol) {
	if (!std::isgraph(static_cast<unsigned char>(symbol))) {
		throw std::invalid_argument("Символ клетки должен быть видимым");
	}
	symbols_.at(static_cast<std::size_t>(kind)) = symbol;
}

void CellStyleTable::SetColor(CellKind kind, ViewMode mode,
							  const std::string& color_code) {
	colors_.at(static_cast<std::size_t>(kind)).at(static_cast<std::size_t>(mode)) =
		color_code;
}

void CellStyleTable::FillStandard() {
	SetSymbol(CellKind::kHidden, '?');
	SetSymbol(CellKind::kFloor, '.');
	SetSymbol(CellKind::kRoughFloor, '.');
	SetSymbol(CellKind::kWall, '#');
	SetSymbol(CellKind::kFactory, 'F');
	SetSymbol(CellKind::kPlayer, 'P');
	SetSymbol(CellKind::kEnemy, 'E');
	SetSymbol(CellKind::kStatusCell, '.');
	for (auto& kind_colors : colors_) {
		kind_colors.fill("");
	}
	SetColor(CellKind::kEnemy, ViewMode::kEnemies, *palette_.FindCode("red"));
	SetColor(CellKind::kWall, ViewMode::kImpassable, *palette_.FindCode("on_yellow"));
	SetColor(CellKind::kFactory, ViewMode::kImpassable,
			 *palette_.FindCode("on_yellow"));
	SetColor(CellKind::kStatusCell, ViewMode::kStatusCells,
			 *palette_.FindCode("on_magenta"));
}
