#pragma once

#include <SFML/Graphics.hpp>
#include "IState.h"

using namespace std;

class Agent
{
private:
	IState* m_curState;
	sf::CircleShape m_shape;
	float m_speed = 2.0f;
	sf::RenderWindow& m_win;
	sf::Vector2f m_direction;

public:
	Agent(sf::RenderWindow& win);
	~Agent();

	void update();
	void draw(sf::RenderWindow& window);
	void changeState(IState* newState);

	void setDirection(const sf::Vector2f& direction) { m_direction = direction; }
	sf::CircleShape& getShape() { return m_shape; }
	float getSpeed() const { return m_speed; }
	sf::RenderWindow& getWindow() const { return m_win; }
};

