#ifndef INPUT_ACTION_H_
#define INPUT_ACTION_H_

// Действия, которые назначаются на клавиши в файле управления
enum class InputAction {
	kMoveUp,
	kMoveDown,
	kMoveLeft,
	kMoveRight,
	kAbility1,
	kAbility2,
	kAbility3,
	kAbility4,
	kUseItem,
	kSwitchView,
	kEndTurn,
	kSave,
	kLoad,
	kExitToMenu,
	kCount
};

#endif  // INPUT_ACTION_H_
