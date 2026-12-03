#ifndef LEVEL_BLUEPRINT_H_
#define LEVEL_BLUEPRINT_H_

#include <string>
#include <vector>

#include "Position.h"

// Карта уровня, прочитанная из файла: прямоугольник символов
class LevelBlueprint {
 public:
	static constexpr char kFloor = '.';
	static constexpr char kWall = '#';
	static constexpr char kFactory = 'F';
	static constexpr char kPlayerStart = 'P';
	static constexpr char kEnemy = 'E';

	explicit LevelBlueprint(std::vector<std::string> rows);

	int GetRowCount() const;
	int GetColumnCount() const;
	char GetSymbol(const Position& position) const;
	Position GetPlayerStart() const;
	// Левые верхние углы заводов
	std::vector<Position> GetFactoryCorners() const;

 private:
	void CheckShape() const;
	void CheckSymbols() const;
	// Бросает исключение, если клетки F не складываются в квадраты 2x2
	void CheckFactories() const;
	void CoverFactory(int row, int column,
					  std::vector<std::vector<bool>>& is_covered) const;
	bool IsKnownSymbol(char symbol) const;
	bool IsFactoryAt(int row, int column) const;

	std::vector<std::string> rows_;
};

#endif  // LEVEL_BLUEPRINT_H_
