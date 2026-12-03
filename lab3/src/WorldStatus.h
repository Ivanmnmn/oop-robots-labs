#ifndef WORLD_STATUS_H_
#define WORLD_STATUS_H_

// Состояние мира после завершения хода
enum class WorldStatus {
	kRunning,
	kLevelCleared,
	kPlayerDestroyed
};

#endif  // WORLD_STATUS_H_
