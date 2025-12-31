#include "Agent.h"
#include <iostream>

Agent::Agent(sf::RenderWindow& win) : m_curState(nullptr), m_win(win)
{
	// Agent 모양 만들기
	m_shape.setRadius(25.f);
	m_shape.setOrigin(25.f, 25.f);
	m_shape.setPosition(100.f, 100.f);
}

Agent::~Agent()
{
	if (m_curState)
	{
		m_curState->onExit(this);
		delete m_curState;
		m_curState = nullptr;
	}
}

void Agent::update()
{
	float angle = atan2(m_direction.y, m_direction.x) * 180 / 3.14159265f;
	m_shape.setRotation(angle);

	if (m_curState)
	{
		m_curState->update(this);
	}
}

void Agent::draw(sf::RenderWindow& window)
{
	sf::RectangleShape rect(sf::Vector2f(10.f, 50.f));
	rect.setOrigin(5.f, 0.f);
	rect.setRotation(m_shape.getRotation() - 90.f);
	rect.setPosition(m_shape.getPosition());

	window.draw(m_shape);
	window.draw(rect);
}

void Agent::changeState(IState* newState)
{
	if (m_curState)
	{
		m_curState->onExit(this);
		delete m_curState;
	}

	m_curState = newState;
	m_curState->onEnter(this);
}
