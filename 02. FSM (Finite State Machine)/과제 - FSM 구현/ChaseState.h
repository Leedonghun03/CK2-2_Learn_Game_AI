#pragma once

#include "IState.h"

class ChaseState : public IState
{
private:
	float m_loseDistance = 300.f;

public:
	// IState을(를) 통해 상속됨
	void onEnter(Agent* agent) override;
	void update(Agent* agent) override;
	void onExit(Agent* agent) override;
};
