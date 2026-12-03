#include "ConsoleRenderer.h"

#include <memory>

ConsoleRenderer::ConsoleRenderer(std::ostream& output) : output_(output) {}

void ConsoleRenderer::RenderField(const Field& field,
								  const VisibilityTracker& tracker) const {
	output_ << '\n';
	for (int row = 0; row < field.GetRowCount(); ++row) {
		for (int column = 0; column < field.GetColumnCount(); ++column) {
			Position position(row, column);
			output_ << GetCellSymbol(field.GetCell(position),
									 tracker.IsVisible(position),
									 tracker.IsKnownImpassable(position))
					<< ' ';
		}
		output_ << '\n';
	}
}

void ConsoleRenderer::RenderStatus(const Robot& player, int turn_number) const {
	output_ << "\nХод " << turn_number << " | Ранг " << player.GetRank()
			<< " | Здоровье " << player.GetHealth() << "/" << player.GetMaxHealth()
			<< " | Энергия " << player.GetEnergy() << "/" << player.GetMaxEnergy()
			<< " | Опыт " << player.GetExperience() << "/"
			<< player.GetExperienceForRank() << " | Очки хода "
			<< player.GetMovementPointsLeft() << '\n';
	output_ << "P - вы, E - враг, F - завод, # - стена, ? - не видно, "
			   "цифра - сложность клетки (сколько очков хода стоит вход)\n";
	output_ << "w/a/s/d - шаг или действие, e - закончить ход, q - выход\n> ";
}

void ConsoleRenderer::RenderMoveResult(MoveResult result) const {
	if (result == MoveResult::kBlocked) {
		output_ << "Туда пройти нельзя.\n";
	} else if (result == MoveResult::kNotEnoughEnergy) {
		output_ << "Не хватает энергии для действия.\n";
	} else if (result == MoveResult::kNotEnoughMovementPoints) {
		output_ << "Не хватает очков хода, чтобы зайти на эту клетку.\n";
	}
}

void ConsoleRenderer::RenderUnknownCommand() const {
	output_ << "Неизвестная команда.\n";
}

void ConsoleRenderer::RenderGameResult(GameStatus status) const {
	if (status == GameStatus::kWon) {
		output_ << "\nВсе вражеские роботы уничтожены. Уровень пройден!\n";
	} else if (status == GameStatus::kLost) {
		output_ << "\nВаш робот уничтожен. Поражение.\n";
	} else if (status == GameStatus::kQuit) {
		output_ << "\nИгра завершена.\n";
	}
}

char ConsoleRenderer::GetCellSymbol(const Cell& cell, bool is_visible,
									bool is_known_impassable) const {
	if (!is_visible) {
		// Увиденные стены и заводы остаются на карте и вне зоны видимости
		return is_known_impassable ? GetTerrainSymbol(cell) : '?';
	}
	std::shared_ptr<Robot> occupant = cell.GetOccupant();
	if (occupant != nullptr) {
		return GetRobotSymbol(*occupant);
	}
	return GetTerrainSymbol(cell);
}

char ConsoleRenderer::GetTerrainSymbol(const Cell& cell) const {
	if (cell.HasFactory()) {
		return 'F';
	}
	if (!cell.IsPassable()) {
		return '#';
	}
	if (cell.GetMoveCost() == 1) {
		return '.';
	}
	return static_cast<char>('0' + cell.GetMoveCost());
}

char ConsoleRenderer::GetRobotSymbol(const Robot& robot) const {
	return robot.GetTeam() == Team::kPlayer ? 'P' : 'E';
}
