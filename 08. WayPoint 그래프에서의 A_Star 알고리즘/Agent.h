#pragma once

#include <SFML/Graphics.hpp>
#include <vector>

class Agent
{
private:
	sf::CircleShape m_shape;
	float m_speed;
	std::vector<sf::Vector2f> m_path;
	int m_currentPathIndex;

public:
	Agent(const sf::Vector2f& startPosition, float speed);

	void setPath(const std::vector<sf::Vector2f>& newPath);
	void update(float dt);
	void draw(sf::RenderWindow& window);

	sf::Vector2f getPosition() const { return m_shape.getPosition(); }
};

