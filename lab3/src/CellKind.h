#ifndef CELL_KIND_H_
#define CELL_KIND_H_

// Что видно в клетке с точки зрения отображения
enum class CellKind {
	kHidden,
	kFloor,
	kRoughFloor,
	kWall,
	kFactory,
	kPlayer,
	kEnemy,
	kStatusCell,
	kCount
};

#endif  // CELL_KIND_H_
