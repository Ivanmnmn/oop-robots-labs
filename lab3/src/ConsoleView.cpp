#include "ConsoleView.h"

#include <iomanip>
#include <memory>

#include "ConsoleColors.h"

ConsoleView::ConsoleView(std::ostream& output, const CellStyle& style)
	: output_(output), style_(style), view_mode_(ViewMode::kStandard) {}

void ConsoleView::SetControlsHint(const std::string& hint) {
	controls_hint_ = hint;
}

void ConsoleView::OnEvent(const GameEvent& event) {
	output_ << (event.IsError() ? "[!] " : "* ") << event.GetMessage() << '\n';
}

void ConsoleView::OnWorldChanged(const GameWorld& world) {
	RenderField(world);
	RenderPlayerInfo(world);
	output_ << "Режим отображения: "
			<< kViewModeNames[static_cast<std::size_t>(view_mode_)] << '\n';
	output_ << "Обозначения: " << style_.GetSymbol(CellKind::kPlayer) << " - вы, "
			<< style_.GetSymbol(CellKind::kEnemy) << " - враг, "
			<< style_.GetSymbol(CellKind::kFactory) << " - завод, "
			<< style_.GetSymbol(CellKind::kWall) << " - стена, "
			<< style_.GetSymbol(CellKind::kHidden)
			<< " - не видно, цифра - сложность клетки\n";
	output_ << "Управление: " << controls_hint_ << "\n> ";
	output_.flush();
}

void ConsoleView::OnChoiceRequested(const std::string& title,
									const std::vector<std::string>& options) {
	output_ << '\n' << title << ":\n";
	for (std::size_t index = 0; index < options.size(); ++index) {
		output_ << "  " << index + 1 << ") " << options[index] << '\n';
	}
	output_ << "> ";
	output_.flush();
}

void ConsoleView::OnTargetRequested() {
	output_ << "Цель (строка столбец): ";
	output_.flush();
}

void ConsoleView::OnViewSwitchRequested() {
	int next_mode = (static_cast<int>(view_mode_) + 1) % kViewModeCount;
	view_mode_ = static_cast<ViewMode>(next_mode);
}

void ConsoleView::RenderField(const GameWorld& world) const {
	const Field& field = world.GetLevel().GetField();
	output_ << '\n';
	RenderColumnNumbers(field.GetColumnCount());
	for (int row = 0; row < field.GetRowCount(); ++row) {
		output_ << std::setw(2) << row << ' ';
		for (int column = 0; column < field.GetColumnCount(); ++column) {
			RenderCell(world, Position(row, column));
		}
		output_ << '\n';
	}
}

void ConsoleView::RenderColumnNumbers(int column_count) const {
	output_ << "   ";
	for (int column = 0; column < column_count; ++column) {
		output_ << std::setw(2) << column << ' ';
	}
	output_ << '\n';
}

void ConsoleView::RenderCell(const GameWorld& world,
							 const Position& position) const {
	CellKind kind = Classify(world, position);
	char symbol = style_.GetSymbol(kind);
	int move_cost = world.GetLevel().GetField().GetCell(position).GetMoveCost();
	bool shows_cost = kind == CellKind::kRoughFloor ||
					  (kind == CellKind::kStatusCell && move_cost > 1);
	if (shows_cost) {
		// Сложность клетки - полезная информация, её показываем цифрой
		symbol = static_cast<char>('0' + move_cost);
	}
	std::string color = style_.GetColor(kind, view_mode_);
	output_ << color << ' ' << symbol << ' '
			<< (color.empty() ? "" : ConsoleColors::kReset);
}

CellKind ConsoleView::Classify(const GameWorld& world,
							   const Position& position) const {
	const VisibilityTracker& visibility = world.GetVisibility();
	const Cell& cell = world.GetLevel().GetField().GetCell(position);
	bool is_visible = visibility.IsVisible(position);
	CellKind kind = CellKind::kFloor;
	std::shared_ptr<Robot> occupant = cell.GetOccupant();
	if (!is_visible && !visibility.IsKnownImpassable(position)) {
		kind = CellKind::kHidden;
	} else if (is_visible && occupant != nullptr) {
		kind = occupant->GetTeam() == Team::kPlayer ? CellKind::kPlayer
													: CellKind::kEnemy;
	} else if (cell.HasFactory()) {
		kind = CellKind::kFactory;
	} else if (!cell.IsPassable()) {
		kind = CellKind::kWall;
	} else if (cell.HasStatuses()) {
		kind = CellKind::kStatusCell;
	} else if (cell.GetMoveCost() > 1) {
		kind = CellKind::kRoughFloor;
	}
	return kind;
}

void ConsoleView::RenderPlayerInfo(const GameWorld& world) const {
	const Robot& player = world.GetPlayer();
	const WorldProgress& progress = world.GetProgress();
	output_ << "\nУровень " << progress.level_number << " | Ход "
			<< progress.turn_number << " | Ранг " << player.GetRank()
			<< " | Здоровье " << player.GetHealth() << "/" << player.GetMaxHealth()
			<< " | Атака " << player.GetAttack() << " | Энергия "
			<< player.GetEnergy() << "/" << player.GetMaxEnergy() << " | Опыт "
			<< player.GetExperience() << "/" << player.GetExperienceForRank()
			<< " | Очки хода " << player.GetMovementPointsLeft() << " | Врагов "
			<< world.GetLevel().GetEnemies().size() << '\n';
	RenderStatuses(player);
	RenderAbilities(player);
	RenderInventory(player);
	RenderDifficulty(world);
}

void ConsoleView::RenderStatuses(const Robot& player) const {
	output_ << "Статусы:";
	if (player.GetStatuses().GetAll().empty()) {
		output_ << " нет";
	}
	for (const std::unique_ptr<Status>& status : player.GetStatuses().GetAll()) {
		output_ << ' ' << status->GetName() << '(' << status->GetAmount() << ')';
	}
	output_ << '\n';
}

void ConsoleView::RenderAbilities(const Robot& player) const {
	const AbilitySet& abilities = player.GetAbilities();
	output_ << "Способности:";
	for (int slot = 0; slot < abilities.GetCount(); ++slot) {
		const Ability& ability = abilities.Get(slot);
		output_ << "  " << slot + 1 << ") " << ability.GetName() << " ур."
				<< ability.GetLevel() << " (" << ability.GetEnergyCost() << " эн.)";
	}
	output_ << '\n';
}

void ConsoleView::RenderInventory(const Robot& player) const {
	if (!player.HasInventory()) {
		return;
	}
	const Inventory& inventory = player.GetInventory();
	output_ << "Инвентарь (" << inventory.GetItemCount() << "/"
			<< inventory.GetCapacity() << "):";
	for (int slot = 0; slot < inventory.GetItemCount(); ++slot) {
		output_ << "  " << slot + 1 << ") " << inventory.GetItem(slot).GetName();
	}
	output_ << '\n';
}

void ConsoleView::RenderDifficulty(const GameWorld& world) const {
	const Difficulty& difficulty = world.GetDifficulty();
	output_ << "Сложность: " << difficulty.GetName();
	for (const std::string& modifier : difficulty.DescribeModifiers()) {
		output_ << " | " << modifier;
	}
	output_ << '\n';
}
