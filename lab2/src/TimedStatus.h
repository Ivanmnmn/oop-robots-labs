#ifndef TIMED_STATUS_H_
#define TIMED_STATUS_H_

#include "StatusBase.h"

// Статус, действующий несколько ходов. При повторном наложении
// длительности складываются.
class TimedStatus : public StatusBase {
 public:
	int GetAmount() const override;
	void StackWith(const Status& same_status) override;
	bool IsExpired() const override;
	int OnTurnEnd() override;

 protected:
	explicit TimedStatus(int turns);

 private:
	int remaining_turns_;
};

#endif  // TIMED_STATUS_H_
