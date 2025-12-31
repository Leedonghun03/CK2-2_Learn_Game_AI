#include "Agent.h"
#include "VectorUtill.h"

Agent::Agent(float x, float y)
{
	m_Position = { x, y };
	m_Velocity = { 0, 0 };
	m_Shape = sf::CircleShape(20.f);
	m_Shape.setOrigin(20.0f, 20.0f);
	m_Shape.setFillColor(sf::Color::Cyan);
}

void Agent::ApplyForce(const sf::Vector2f& force)
{
	// 질량 m = 1로 가정. F = a
	m_Velocity += force;
}

void Agent::Seek(const sf::Vector2f& target)
{
	// 1. 원하는 속도
	sf::Vector2f Desired_vel = target - m_Position;
	Desired_vel = normalize(Desired_vel) * m_MaxSpeed;

	// 2. 조항력(힘) 계산 == 속도의 변화량 계산
	sf::Vector2f Steering_Force = Desired_vel - m_Velocity;

	// 3. 조항력 제한
	if (VectorLenght(Steering_Force) > m_MaxForce)
	{
		Steering_Force = normalize(Steering_Force) * m_MaxForce;
	}

	// 4. 힘 적용
	ApplyForce(Steering_Force);
}

void Agent::Flee(const sf::Vector2f& target)
{
	// 1. 원하는 속도
	sf::Vector2f Desired_vel = m_Position - target;
	Desired_vel = normalize(Desired_vel) * m_MaxSpeed;

	// 2. 조항력(힘) 계산 == 속도의 변화량 계산
	sf::Vector2f Steering_Force = Desired_vel - m_Velocity;

	// 3. 조항력 제한
	if (VectorLenght(Steering_Force) > m_MaxForce)
	{
		Steering_Force = normalize(Steering_Force) * m_MaxForce;
	}

	ApplyForce(Steering_Force);
}

void Agent::Arrive(const sf::Vector2f& target)
{
	// 1. 원하는 속도
	sf::Vector2f Desired_vel = target - m_Position;
	float Distance = VectorLenght(Desired_vel);
	
	float Slowing_Radius = 100.0f;
	if (Distance < Slowing_Radius)
	{
		float Ramped_Speed = m_MaxSpeed * (Distance / Slowing_Radius);
		Desired_vel = normalize(Desired_vel) * Ramped_Speed;
	}
	else
	{
		Desired_vel = normalize(Desired_vel) * m_MaxSpeed;
	}

	sf::Vector2f Steering_Force = Desired_vel - m_Velocity;
	if (VectorLenght(Steering_Force) > m_MaxForce)
	{
		Steering_Force = normalize(Steering_Force) * m_MaxForce;
	}
	
	// 4. 힘 적용
	ApplyForce(Steering_Force);
}

void Agent::update()
{
	// 속도 제한
	if (VectorLenght(m_Velocity) > m_MaxSpeed)
		m_Velocity = normalize(m_Velocity) * m_MaxSpeed;

	// 속도에 따른 위치 설정
	m_Position += m_Velocity;
	m_Shape.setPosition(m_Position);
}

void Agent::draw(sf::RenderWindow& window)
{
	window.draw(m_Shape);
}
