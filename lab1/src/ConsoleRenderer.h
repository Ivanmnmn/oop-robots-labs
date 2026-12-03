#ifndef CONSOLE_RENDERER_H_
#define CONSOLE_RENDERER_H_

#include <ostream>

#include "Field.h"
#include "GameStatus.h"
#include "MoveResult.h"
#include "Robot.h"
#include "VisibilityTracker.h"

class ConsoleRenderer {
 public:
	explicit ConsoleRenderer(std::ostream& output);

	void RenderField(const Field& field, const VisibilityTracker& tracker) const;
	void RenderStatus(const Robot& player, int turn_number) const;
	void RenderMoveResult(MoveResult result) const;
	void RenderUnknownCommand() const;
	void RenderGameResult(GameStatus status) const;

 private:
	char GetCellSymbol(const Cell& cell, bool is_visible,
					   bool is_known_impassable) const;
	char GetTerrainSymbol(const Cell& cell) const;
	char GetRobotSymbol(const Robot& robot) const;

	std::ostream& output_;
};

#endif  // CONSOLE_RENDERER_H_
