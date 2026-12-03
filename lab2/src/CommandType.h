#ifndef COMMAND_TYPE_H_
#define COMMAND_TYPE_H_

enum class CommandType {
	kMove,
	kUseAbility,
	kUseItem,
	kSwitchView,
	kEndTurn,
	kQuit,
	kUnknown
};

#endif  // COMMAND_TYPE_H_
