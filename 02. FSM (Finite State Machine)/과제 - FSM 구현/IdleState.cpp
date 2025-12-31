#include "IdleState.h"

#include <iostream>
#include "Agent.h"
#include "PatrolState.h"


void IdleState::onEnter(Agent* agent)
{
	cout << "Entering Idle State" << endl;
	agent->getShape().setFillColor(sf::Color::Blue);
	m_idleTime = 0.0f;
}

void IdleState::update(Agent* agent)
{
	float deltaTime = m_clock.getElapsedTime().asSeconds();
	m_clock.restart();
	
	m_idleTime += deltaTime;

	if (m_idleTime >= m_maxIdleTime)
	{
		agent->changeState(new PatrolState());
	}
}

void IdleState::onExit(Agent* agent)
{
	cout << "Exiting Idle State" << endl;
}
