#include "AbilityContext.h"

AbilityContext::AbilityContext(Robot& user, Field& field, RobotMover& mover)
	: user_(user), field_(field), mover_(mover) {}

Robot& AbilityContext::GetUser() const {
	return user_;
}

Field& AbilityContext::GetField() const {
	return field_;
}

RobotMover& AbilityContext::GetMover() const {
	return mover_;
}

Position AbilityContext::GetUserPosition() const {
	return field_.FindRobotPosition(user_);
}

bool AbilityContext::IsInRange(const Position& target, int range) const {
	return field_.IsInside(target) &&
		   GetUserPosition().GetChebyshevDistanceTo(target) <= range;
}
