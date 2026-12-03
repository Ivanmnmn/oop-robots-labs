#include "ConsoleRenderer.h"

#include <iomanip>
#include <memory>

ConsoleRenderer::ConsoleRenderer(std::ostream& output)
	: output_(output), view_mode_(ViewMode::kStandard) {}

void ConsoleRenderer::SwitchViewMode() {
	int next_mode = (static_cast<int>(view_mode_) + 1) % kViewModeCount;
	view_mode_ = static_cast<ViewMode>(next_mode);
}

void ConsoleRenderer::RenderField(const Field& field,
								  const VisibilityTracker& tracker) const {
	output_ << '\n';
	RenderColumnNumbers(field.GetColumnCount());
	for (int row = 0; row < field.GetRowCount(); ++row) {
		output_ << std::setw(2) << row << ' ';
		for (int column = 0; column < field.GetColumnCount(); ++column) {
			Position position(row, column);
			const Cell& cell = field.GetCell(position);
			bool is_visible = tracker.IsVisible(position);
			bool is_known_impassable = tracker.IsKnownImpassable(position);
			std::string color =
				GetHighlightColor(cell, is_visible, is_known_impassable);
			output_ << color << ' '
					<< GetCellSymbol(cell, is_visible, is_known_impassable)
					<< ' ' << (color.empty() ? "" : kResetColor);
		}
		output_ << '\n';
	}
}

void ConsoleRenderer::RenderStatus(const Robot& player, int turn_number) const {
	output_ << "\nХод " << turn_number << " | Ранг " << player.GetRank()
			<< " | Здоровье " << player.GetHealth() << "/" << player.GetMaxHealth()
			<< " | Атака " << player.GetAttack()
			<< " | Энергия " << player.GetEnergy() << "/" << player.GetMaxEnergy()
			<< " | Опыт " << player.GetExperience() << "/"
			<< player.GetExperienceForRank() << " | Очки хода "
			<< player.GetMovementPointsLeft() << '\n';
	RenderStatuses(player);
	RenderAbilities(player.GetAbilities());
	RenderInventory(player);
	output_ << "Режим отображения: " << names_.GetViewModeName(view_mode_) << '\n';
	RenderControls();
}

void ConsoleRenderer::RenderMoveResult(MoveResult result) const {
	switch (result) {
		case MoveResult::kBlocked:
			output_ << "Туда пройти нельзя.\n";
			break;
		case MoveResult::kNotEnoughEnergy:
			output_ << "Не хватает энергии для действия.\n";
			break;
		case MoveResult::kNotEnoughMovementPoints:
			output_ << "Не хватает очков хода, чтобы зайти на эту клетку.\n";
			break;
		case MoveResult::kSlowed:
			output_ << "Робот замедлен и не может двигаться в этом ходу.\n";
			break;
		case MoveResult::kMoved:
		case MoveResult::kInteracted:
			break;
	}
}

void ConsoleRenderer::RenderAbilityResult(AbilityResult result) const {
	switch (result) {
		case AbilityResult::kUsed:
			output_ << "Способность применена.\n";
			break;
		case AbilityResult::kNoSuchAbility:
			output_ << "Нет способности с таким номером.\n";
			break;
		case AbilityResult::kNotEnoughEnergy:
			output_ << "Не хватает энергии на способность.\n";
			break;
		case AbilityResult::kInvalidTarget:
			output_ << "Неподходящая цель для способности.\n";
			break;
		case AbilityResult::kBlockedByOverload:
			output_ << "Перегрузка! Способность не сработала, перегрузка снята.\n";
			break;
	}
}

void ConsoleRenderer::RenderItemUsed(ItemType type) const {
	output_ << "Использован предмет: " << names_.GetItemName(type) << ".\n";
}

void ConsoleRenderer::RenderNoSuchItem() const {
	output_ << "Нет предмета с таким номером.\n";
}

void ConsoleRenderer::RenderTargetPrompt() const {
	output_ << "Цель (строка столбец): ";
}

void ConsoleRenderer::RenderStartingAbilityChoice(
	const std::vector<AbilityType>& types) const {
	output_ << "Выберите стартовую способность:\n";
	for (std::size_t index = 0; index < types.size(); ++index) {
		output_ << index + 1 << ") " << names_.GetAbilityName(types[index]) << '\n';
	}
	output_ << "> ";
}

void ConsoleRenderer::RenderRankRewards(
	const std::vector<RankReward>& rewards) const {
	output_ << "\nНовый ранг! Выберите награду:\n";
	for (std::size_t index = 0; index < rewards.size(); ++index) {
		const RankReward& reward = rewards[index];
		output_ << index + 1 << ") ";
		if (reward.current_level == 0) {
			output_ << "Новая способность: "
					<< names_.GetAbilityName(reward.ability_type);
		} else {
			output_ << "Улучшить: " << names_.GetAbilityName(reward.ability_type)
					<< " (ур. " << reward.current_level << " -> "
					<< reward.current_level + 1 << ")";
		}
		output_ << '\n';
	}
	output_ << "> ";
}

void ConsoleRenderer::RenderInvalidChoice() const {
	output_ << "Нет такого варианта, попробуйте ещё раз.\n> ";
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

void ConsoleRenderer::RenderColumnNumbers(int column_count) const {
	output_ << "   ";
	for (int column = 0; column < column_count; ++column) {
		output_ << std::setw(2) << column << ' ';
	}
	output_ << '\n';
}

void ConsoleRenderer::RenderStatuses(const Robot& player) const {
	output_ << "Статусы:";
	if (player.GetStatuses().GetAll().empty()) {
		output_ << " нет";
	}
	for (const std::unique_ptr<Status>& status : player.GetStatuses().GetAll()) {
		output_ << ' ' << names_.GetStatusName(status->GetType()) << '('
				<< status->GetAmount() << ')';
	}
	output_ << '\n';
}

void ConsoleRenderer::RenderAbilities(const AbilitySet& abilities) const {
	output_ << "Способности:";
	for (int slot = 0; slot < abilities.GetCount(); ++slot) {
		const Ability& ability = abilities.Get(slot);
		output_ << "  " << slot + 1 << ") "
				<< names_.GetAbilityName(ability.GetType()) << " ур."
				<< ability.GetLevel() << " (" << ability.GetEnergyCost()
				<< " эн.)";
	}
	output_ << '\n';
}

void ConsoleRenderer::RenderInventory(const Robot& player) const {
	if (!player.HasInventory()) {
		return;
	}
	const Inventory& inventory = player.GetInventory();
	output_ << "Инвентарь (" << inventory.GetItemCount() << "/"
			<< inventory.GetCapacity() << "):";
	for (int slot = 0; slot < inventory.GetItemCount(); ++slot) {
		output_ << "  " << slot + 1 << ") "
				<< names_.GetItemName(inventory.GetItem(slot).GetType());
	}
	output_ << '\n';
}

void ConsoleRenderer::RenderControls() const {
	output_ << "P - вы, E - враг, F - завод, # - стена, ? - не видно, "
			   "цифра - сложность клетки (сколько очков хода стоит вход)\n";
	output_ << "w/a/s/d - шаг или атака, 1-4 - способность, u N - предмет N, "
			   "v - режим отображения, e - конец хода, q - выход\n> ";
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

std::string ConsoleRenderer::GetHighlightColor(const Cell& cell, bool is_visible,
											   bool is_known_impassable) const {
	switch (view_mode_) {
		case ViewMode::kStandard:
			return "";
		case ViewMode::kEnemies: {
			std::shared_ptr<Robot> occupant = cell.GetOccupant();
			bool is_enemy = is_visible && occupant != nullptr &&
							occupant->GetTeam() == Team::kEnemy;
			return is_enemy ? kEnemyColor : "";
		}
		case ViewMode::kImpassable: {
			bool is_impassable =
				is_visible ? !cell.IsPassable() : is_known_impassable;
			return is_impassable ? kImpassableColor : "";
		}
		case ViewMode::kStatusCells:
			return is_visible && cell.HasStatuses() ? kStatusCellColor : "";
	}
	return "";
}
