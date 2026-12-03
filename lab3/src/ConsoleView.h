#ifndef CONSOLE_VIEW_H_
#define CONSOLE_VIEW_H_

#include <array>
#include <ostream>
#include <string>
#include <vector>

#include "CellKind.h"
#include "CellStyle.h"
#include "GameObserver.h"
#include "GameWorld.h"
#include "ViewMode.h"

// Консольная визуализация: получает от игры уведомления и рисует поле,
// характеристики игрока, сообщения и меню
class ConsoleView : public GameObserver {
 public:
	ConsoleView(std::ostream& output, const CellStyle& style);

	// Подсказку по управлению передаёт программа (визуализация не зависит
	// от системы ввода и не знает раскладку сама)
	void SetControlsHint(const std::string& hint);

	void OnEvent(const GameEvent& event) override;
	void OnWorldChanged(const GameWorld& world) override;
	void OnChoiceRequested(const std::string& title,
						   const std::vector<std::string>& options) override;
	void OnTargetRequested() override;
	void OnViewSwitchRequested() override;

 private:
	static constexpr int kViewModeCount = 4;
	static constexpr std::array<const char*, kViewModeCount> kViewModeNames = {
		"стандартный", "подсветка врагов", "подсветка непроходимых клеток",
		"подсветка клеток со статусами"};

	void RenderField(const GameWorld& world) const;
	void RenderColumnNumbers(int column_count) const;
	void RenderCell(const GameWorld& world, const Position& position) const;
	CellKind Classify(const GameWorld& world, const Position& position) const;
	void RenderPlayerInfo(const GameWorld& world) const;
	void RenderStatuses(const Robot& player) const;
	void RenderAbilities(const Robot& player) const;
	void RenderInventory(const Robot& player) const;
	void RenderDifficulty(const GameWorld& world) const;

	std::ostream& output_;
	const CellStyle& style_;
	ViewMode view_mode_;
	std::string controls_hint_;
};

#endif  // CONSOLE_VIEW_H_
