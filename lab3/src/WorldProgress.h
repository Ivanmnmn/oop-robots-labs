#ifndef WORLD_PROGRESS_H_
#define WORLD_PROGRESS_H_

// Где игрок находится в игре: уровень, ход и что уже сделано в этом ходу
struct WorldProgress {
	int level_number;
	int turn_number;
	// Ход игрока начат (сохраниться можно посреди хода)
	bool is_turn_started;
	int abilities_used_this_turn;
};

#endif  // WORLD_PROGRESS_H_
