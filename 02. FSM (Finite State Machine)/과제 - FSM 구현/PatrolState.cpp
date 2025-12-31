#include "PatrolState.h"

#include <iostream>
#include <vector>
#include "Agent.h"
#include "ChaseState.h"
#include "IdleState.h"

PatrolState::PatrolState()
{
	m_patrolPoints.push_back({ 100.0f, 100.0f });
	m_patrolPoints.push_back({ 700.0f, 100.0f });
	m_patrolPoints.push_back({ 100.0f, 700.0f });
	m_patrolPoints.push_back({ 700.0f, 700.0f });
	
	m_curPointIndex = 0;
}

void PatrolState::onEnter(Agent* agent)
{
	cout << "Entering PatrolState State" << endl;
	agent->getShape().setFillColor(sf::Color::Green);

	sf::Vector2f agentPos = agent->getShape().getPosition();

	for (int i = 0; i < m_patrolPoints.size() - 1; i++)
	{
		sf::Vector2f targetPos = m_patrolPoints[i];
		sf::Vector2f direction = targetPos - agentPos;
		float directionLength = sqrt(direction.x * direction.x + direction.y * direction.y);

		if (directionLength <= m_detectionRadius)
		{
			m_curPointIndex = (i + 1) % m_patrolPoints.size();
		}
	}
}

void PatrolState::update(Agent* agent)
{
	sf::Vector2f mousePos = static_cast<sf::Vector2f>(sf::Mouse::getPosition(agent->getWindow()));
	sf::Vector2f agentPos = agent->getShape().getPosition();
	float distance = sqrt(pow(mousePos.x - agentPos.x, 2) + pow(mousePos.y - agentPos.y, 2));

	if (distance < m_detectionRadius)
	{
		agent->changeState(new ChaseState());
		return;
	}

	sf::Vector2f targetPos = m_patrolPoints[m_curPointIndex];
	sf::Vector2f direction = targetPos - agentPos;
	float directionLength = sqrt(direction.x * direction.x + direction.y * direction.y);

	agent->setDirection(direction / directionLength);

	if (directionLength <= 2.0f)
	{
		agent->changeState(new IdleState());
	}
	else
	{
		sf::Vector2f normalizeDir = direction / directionLength;
		agent->getShape().move(normalizeDir * agent->getSpeed());
	}
}

void PatrolState::onExit(Agent* agent)
{
	cout << "Exiting Patrol State" << endl;
}
