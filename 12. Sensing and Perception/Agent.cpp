#include "Agent.h"

inline float vectorLength(const sf::Vector2f& vec)
{
	return std::sqrt(vec.x * vec.x + vec.y * vec.y);
}

inline sf::Vector2f normalize(const sf::Vector2f& vec)
{
	float dist = vectorLength(vec);
	if (dist > 0)
		return vec / dist;
	return vec;
}

// -------- helper functions --------
bool Agent::isInFov(const sf::Vector2f& target) const
{
	// AI의 전방 벡터
	sf::Vector2f forward_vec = normalize(m_velocity);

	// target - pos 벡터
	sf::Vector2f dir_to_target = normalize(target - m_position);

	// 내적
	float dot_prod = forward_vec.x * dir_to_target.x + forward_vec.y * dir_to_target.y;

	// 시야각
	float fov_angle = std::cos(m_fov_angle * 3.141592f / 180.0f);

	return dot_prod > fov_angle;
}

bool Agent::hasLineOfSight(const sf::Vector2f& target, const std::vector<sf::RectangleShape>& obstacles) const
{
	sf::Vector2f dir = target - m_position;
	float dist = vectorLength(dir);

	// 검사할 간격 : 5픽셀
	int num_step = dist / 5.0f;

	// 5픽셀 단위로 충돌 체크
	for (int i = 0; i < num_step; i++)
	{
		// 검사할 위치
		sf::Vector2f curPos = m_position + (normalize(dir) * (float)(i * 5));

		for (auto& obs : obstacles)
		{
			if (obs.getGlobalBounds().contains(curPos)) // 충돌
				return false; // 시야가 막힘
		}
	}

	return true; // 시야 확보
}

float Agent::distance(const sf::Vector2f pos, const sf::Vector2f other) const
{
	float dx = pos.x - other.x;
	float dy = pos.y - other.y;
	float dist = std::sqrt(dx * dx + dy * dy);
	return dist;
}

// -------- 초기화 --------
Agent::Agent(float x, float y)
{
	m_position = { x, y };
	m_velocity = { 1.0f, 0.0f }; // 초기엔 오른쪽을 보도록

	// 삼각형 모양 shape 설정
	m_shape.setPointCount(3);
	m_shape.setPoint(0, { 0, -6 });
	m_shape.setPoint(1, { 0, 6 });
	m_shape.setPoint(2, { 6, 0 });
	m_shape.setFillColor(sf::Color::White);
	m_shape.setPosition(m_position);
}

// -------- Sensing functions --------
bool Agent::canSee(const sf::Vector2f& target, const std::vector<sf::RectangleShape>& obstacles) const
{
	// 1. 거리 검사
	if (distance(m_position, target) > m_view_distance)
		return false;

	// 2. 시야각(FOV) 검사
	if (!isInFov(target))
		return false;

	// 3. 가시선(LOS) 검사
	if (!hasLineOfSight(target, obstacles))
		return false;

	// 모든 검사를 통과
	return true;
}

void Agent::update()
{
	// 키보드 입력에 따라 velocity와 position 변경 로직 코드 작성
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::W))
	{
		m_velocity = sf::Vector2f(0.0f, -1.0f);
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::A))
	{
		m_velocity = sf::Vector2f(-1.0f, 0.0f);
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::S))
	{
		m_velocity = sf::Vector2f(0.0f, 1.0f);
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::D))
	{
		m_velocity = sf::Vector2f(1.0f, 0.0f);
	}

	// 모양 업데이트 – 방향에 따라 모양을 회전
	m_shape.setPosition(m_position);
	float angle1 = atan2(m_velocity.y, m_velocity.x) * 180 / 3.14159f;
	m_shape.setRotation(angle1);

	// 위치 업데이트
	m_position += m_velocity; // 간단히 속도만큼 이동

	// 시야각 시각화 모양 업데이트
	m_fov_shape.clear();
	m_fov_shape.setPrimitiveType(sf::TrianglesFan);

	// 중심점 설정
	m_fov_shape.append(sf::Vertex(m_position, sf::Color(255, 255, 0)));

	// 각도 계산
	float half_fov_rad = m_fov_angle * 3.14159f / 180.f / 2.f;
	angle1 = atan2(m_velocity.y, m_velocity.x);
	for (float angle = -half_fov_rad; angle <= half_fov_rad; angle += 0.1f)
	{
		sf::Vector2f point = m_position + sf::Vector2f(std::cos(angle + angle1), std::sin(angle + angle1)) * m_view_distance;
		m_fov_shape.append(sf::Vertex(point, sf::Color(255, 255, 0)));
	}
}

void Agent::draw(sf::RenderWindow& window)
{
	// 에이전트 그리기
	window.draw(m_shape);
	window.draw(m_fov_shape);
}