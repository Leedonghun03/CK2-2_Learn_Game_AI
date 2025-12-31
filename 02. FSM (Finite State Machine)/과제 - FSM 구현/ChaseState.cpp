#include "ChaseState.h"

#include <iostream>
#include "PatrolState.h"
#include "Agent.h"

using namespace std;

void ChaseState::onEnter(Agent* agent)
{
	cout << "Entering Chase State" << endl;
	agent->getShape().setFillColor(sf::Color::Red);
}

void ChaseState::update(Agent* agent)
{
	sf::Vector2f mousePos = static_cast<sf::Vector2f>(sf::Mouse::getPosition(agent->getWindow()));
	sf::Vector2f agentPos = agent->getShape().getPosition();
	float distance = sqrt(pow(mousePos.x - agentPos.x, 2) + pow(mousePos.y - agentPos.y, 2));

	if (distance > m_loseDistance)
	{
		agent->changeState(new PatrolState());
		return;
	}

	sf::Vector2f direction = mousePos - agentPos;
	float directionLenght = sqrt(direction.x * direction.x + direction.y * direction.y);

	agent->setDirection(direction / directionLenght);

	sf::Vector2f normalizeDir = direction / directionLenght;
	agent->getShape().move(normalizeDir * agent->getSpeed());
}

void ChaseState::onExit(Agent* agent)
{
	cout << "Exiting Chase State" << endl;
}
