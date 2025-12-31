#pragma once

#include <SFML/Graphics.hpp>
#include "IState.h"

using namespace std;

class PatrolState : public IState
{
private:
	vector<sf::Vector2f> m_patrolPoints;
	int m_curPointIndex;
	float m_detectionRadius = 150.f;

public:
	PatrolState();

	// IState을(를) 통해 상속됨
	void onEnter(Agent* agent) override;
	void update(Agent* agent) override;
	void onExit(Agent* agent) override;
};
