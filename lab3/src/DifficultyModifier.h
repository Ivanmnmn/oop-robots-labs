#ifndef DIFFICULTY_MODIFIER_H_
#define DIFFICULTY_MODIFIER_H_

// Модификаторы, которые сложность добавляет случайным образом
enum class DifficultyModifier {
	// Можно использовать только 1 способность 1 раз за ход
	kSingleAbilityPerTurn,
	// Каждый ход к игроку применяется случайный статус
	kRandomStatusEachTurn,
	// Статусы не снимаются при переходе с уровня на уровень
	kStatusesPersist,
	// Нельзя улучшать способности при повышении ранга
	kNoUpgrades
};

#endif  // DIFFICULTY_MODIFIER_H_
