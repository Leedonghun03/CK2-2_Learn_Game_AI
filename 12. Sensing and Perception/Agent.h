#pragma once
#include <SFML/Graphics.hpp>
#include <vector>

class Agent
{
private:
	sf::Vector2f m_position;
	sf::Vector2f m_velocity;

	float m_fov_angle = 60.f; // 시야각 - 120.
	float m_view_distance = 300.f;
	
	// Agent 모양
	sf::ConvexShape m_shape;

	// 시야각 모양 - 원뿔
	sf::VertexArray m_fov_shape;

	// -------- helper functions --------
	// Fov 판정
	bool isInFov(const sf::Vector2f& target) const;
	bool hasLineOfSight(const sf::Vector2f& target, const std::vector<sf::RectangleShape>& obstacles) const;
	float distance(const sf::Vector2f pos, const sf::Vector2f other) const;

public:
	Agent(float x, float y);

	// -------- Sensing functions --------
	// 최종 감지 함수
	bool canSee(const sf::Vector2f& target, const std::vector<sf::RectangleShape>& obstacles) const;

	void update();
	void draw(sf::RenderWindow& window);

	sf::ConvexShape getShape() { return m_shape; }
	void setColor(const sf::Color& color) { m_shape.setFillColor(color); }
};
