#pragma once
#include <SFML/Graphics.hpp>

class Boid
{
private:
	sf::ConvexShape m_shape;
	sf::Vector2f seek(const sf::Vector2f& target);
	float distance(const sf::Vector2f pos, const sf::Vector2f other);
	float vectorLength(const sf::Vector2f& vec);
	sf::Vector2f normalize(const sf::Vector2f& vec);

public:
	sf::Vector2f m_position;
	sf::Vector2f m_velocity;
	float max_speed = 2.0f;
	float max_force = 0.03f;

	Boid(float x, float y);
	void applyForce(const sf::Vector2f& force);

	sf::Vector2f separate(const std::vector<Boid>& boids);
	sf::Vector2f align(const std::vector<Boid>& boids); // 정렬 맞추기
	sf::Vector2f cohere(const std::vector<Boid>& boids);

	void flock(const std::vector<Boid>& boids); // 규칙들을 조합
	void update();
	void borders(int width, int height);
	void draw(sf::RenderWindow& window) { window.draw(m_shape); }
};

