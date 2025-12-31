#include "Agent.h"

Agent::Agent(const sf::Vector2f& startPosition, float speed) : m_speed(speed), m_currentPathIndex(-1)
{
	m_shape.setRadius(12.f);
	m_shape.setOrigin(12.f, 12.f);
	m_shape.setPosition(startPosition);
	m_shape.setFillColor(sf::Color::Green);
}

void Agent::setPath(const std::vector<sf::Vector2f>& newPath)
{
	m_path = newPath;
	m_currentPathIndex = 0;
}

void Agent::update(float dt)
{
	if (m_path.empty() || m_currentPathIndex >= m_path.size())
	{
		return; // 경로가 없으면 이동하지 않음
	}

	// 1. 목표 지점 설정
	sf::Vector2f target = m_path[m_currentPathIndex];

	// 2. 방향 벡터 계산
	sf::Vector2f direction = target - getPosition();
	float distance = std::sqrt(direction.x * direction.x + direction.y * direction.y);

	// 3. 목표에 도달했는지 확인 코드
	if (distance < 5.0f)
	{
		m_currentPathIndex++; // 다음 웨이포인트로
		if (m_currentPathIndex >= m_path.size())
		{
			m_path.clear(); // 모든 경로 이동
			return;
		}
		// 즉시 다음 목표를 향하도록 재설정
		target = m_path[m_currentPathIndex];
		direction = target - getPosition();
		distance = std::sqrt(direction.x * direction.x + direction.y * direction.y);
	}

	// 4. 이동 코드
	if (distance > 0)
	{
		sf::Vector2f velocity = (direction / distance) * m_speed;
		m_shape.move(velocity * dt);
	}
}

void Agent::draw(sf::RenderWindow& window)
{
	// 경로 그리기
	if (!m_path.empty() && m_currentPathIndex < m_path.size())
	{
		for (size_t i = m_currentPathIndex; i < m_path.size() - 1; ++i)
		{
			sf::Vertex line[] = {
				sf::Vertex(m_path[i], sf::Color::Yellow),
				sf::Vertex(m_path[i + 1], sf::Color::Yellow) };
			window.draw(line, 2, sf::Lines);
		}

		// 현재 위치에서 첫 웨이포인트까지 선 긋기
		sf::Vertex line_to_first[] = {
			sf::Vertex(getPosition(), sf::Color::Yellow),
			sf::Vertex(m_path[m_currentPathIndex], sf::Color::Yellow) };

		window.draw(line_to_first, 2, sf::Lines);
	}

	// 에이전트 그리기
	window.draw(m_shape);
}