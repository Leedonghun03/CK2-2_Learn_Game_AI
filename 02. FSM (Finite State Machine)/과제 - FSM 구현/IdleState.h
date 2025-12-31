#pragma once

#include <SFML/Graphics.hpp>
#include "IState.h"

class IdleState : public IState
{
private:
	float m_idleTime;
	float m_maxIdleTime = 3.0f;
	sf::Clock m_clock;

public:
	// IState을(를) 통해 상속됨
	void onEnter(Agent* agent) override;
	void update(Agent* agent) override;
	void onExit(Agent* agent) override;
};

