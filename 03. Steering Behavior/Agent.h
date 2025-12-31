#pragma once

#include <SFML/Graphics.hpp>
#include "IState.h"

using namespace std;

class Agent
{
private:
	sf::CircleShape m_Shape;
	sf::Vector2f m_Position; // 현재 Agent의 위치
	sf::Vector2f m_Velocity; // Agent의 현재 속도
	float m_MaxSpeed = 4.0f;
	float m_MaxForce = 0.1f;

public:
	Agent(float x, float y);

	void ApplyForce(const sf::Vector2f& force);

	// 목표 방향으로 최고 속력으로 추적
	void Seek(const sf::Vector2f& target);
	// 목표 반대 방향으로 최고 속력으로 회피
	void Flee(const sf::Vector2f& target);
	// 목표에 가까워지면 부드럽게 감속
	void Arrive(const sf::Vector2f& target);

	void update();
	void draw(sf::RenderWindow& window);
};

