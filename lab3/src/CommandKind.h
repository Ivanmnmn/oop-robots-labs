#ifndef COMMAND_KIND_H_
#define COMMAND_KIND_H_

// Игровая команда, в которую система ввода превращает нажатую клавишу
enum class CommandKind {
	kMove,
	kUseAbility,
	kUseItem,
	kSwitchView,
	kEndTurn,
	kSave,
	kLoad,
	kExitToMenu,
	kUnknown
};

#endif  // COMMAND_KIND_H_
