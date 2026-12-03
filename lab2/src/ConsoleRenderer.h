#ifndef CONSOLE_RENDERER_H_
#define CONSOLE_RENDERER_H_

#include <array>
#include <ostream>
#include <string>
#include <vector>

#include "AbilityResult.h"
#include "AbilitySet.h"
#include "Field.h"
#include "GameStatus.h"
#include "Item.h"
#include "MoveResult.h"
#include "RankReward.h"
#include "Robot.h"
#include "ViewMode.h"
#include "VisibilityTracker.h"

// Консольная визуализация. Только читает состояние игры и выводит его,
// игровые классы ничего не знают о том, как их рисуют.
class ConsoleRenderer {
 public:
	explicit ConsoleRenderer(std::ostream& output);

	// Переключает режим подсветки по кругу
	void SwitchViewMode();

	void RenderField(const Field& field, const VisibilityTracker& tracker) const;
	void RenderStatus(const Robot& player, int turn_number) const;
	void RenderMoveResult(MoveResult result) const;
	void RenderAbilityResult(AbilityResult result) const;
	void RenderItemUsed(const Item& item) const;
	void RenderNoSuchItem() const;
	void RenderTargetPrompt() const;
	void RenderStartingAbilityChoice(
		const std::vector<std::string>& ability_names) const;
	void RenderRankRewards(const std::vector<RankReward>& rewards) const;
	void RenderInvalidChoice() const;
	void RenderUnknownCommand() const;
	void RenderGameResult(GameStatus status) const;

 private:
	static constexpr int kViewModeCount = 4;
	// Названия режимов в порядке значений ViewMode
	static constexpr std::array<const char*, kViewModeCount> kViewModeNames = {
		"стандартный", "подсветка врагов", "подсветка непроходимых клеток",
		"подсветка клеток со статусами"};
	static constexpr const char* kResetColor = "\033[0m";
	static constexpr const char* kEnemyColor = "\033[1;31m";
	static constexpr const char* kImpassableColor = "\033[30;43m";
	static constexpr const char* kStatusCellColor = "\033[30;45m";

	void RenderColumnNumbers(int column_count) const;
	void RenderStatuses(const Robot& player) const;
	void RenderAbilities(const AbilitySet& abilities) const;
	void RenderInventory(const Robot& player) const;
	void RenderControls() const;

	char GetCellSymbol(const Cell& cell, bool is_visible,
					   bool is_known_impassable) const;
	char GetTerrainSymbol(const Cell& cell) const;
	char GetRobotSymbol(const Robot& robot) const;
	// Цвет подсветки клетки в текущем режиме, пустая строка - без подсветки
	std::string GetHighlightColor(const Cell& cell, bool is_visible,
								  bool is_known_impassable) const;

	std::ostream& output_;
	ViewMode view_mode_;
};

#endif  // CONSOLE_RENDERER_H_
