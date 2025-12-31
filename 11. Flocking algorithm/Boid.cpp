#include "Boid.h"

sf::Vector2f Boid::seek(const sf::Vector2f& target)
{
    sf::Vector2f desierd = target - m_position;
    desierd = normalize(desierd) * max_speed;
    sf::Vector2f steer = desierd - m_velocity;
    if (vectorLength(steer) > max_force)
        steer = normalize(steer) * max_force;
    return steer;
}

float Boid::distance(const sf::Vector2f pos, const sf::Vector2f other)
{
    float dx = pos.x - other.x;
    float dy = pos.y - other.y;
    float dist = std::sqrt(dx * dx + dy * dy);

    return dist;
}

float Boid::vectorLength(const sf::Vector2f& vec)
{
    return std::sqrt(vec.x * vec.x + vec.y * vec.y);
}

sf::Vector2f Boid::normalize(const sf::Vector2f& vec)
{
    float mag = vectorLength(vec);
    if (mag > 0)
        return vec / mag;

    return vec;
}

Boid::Boid(float x, float y)
{
    m_position = { x,y };
    m_velocity = {
        (float)(rand() % 200 - 100) / 100.0f,
        (float)(rand() % 200 - 100) / 100.0f
    };

    // 삼각형 모양으로 Boid 생성
    m_shape.setPointCount(3);
    m_shape.setPoint(0, { 0, -6 });
    m_shape.setPoint(1, { -3, 6 });
    m_shape.setPoint(2, { 3, 6 });
    m_shape.setFillColor(sf::Color::White);
}

void Boid::applyForce(const sf::Vector2f& force)
{
    m_velocity += force;
}

sf::Vector2f Boid::separate(const std::vector<Boid>& boids)
{
    float desired_separation = 25.0f;
    sf::Vector2f steer(0, 0);
    int count = 0;
    for (const auto& other : boids)
    {
        float d = distance(m_position, other.m_position);
        if ((d > 0) && (d < desired_separation))
        {
            sf::Vector2f diff = m_position - other.m_position;
            diff = normalize(diff);
            diff /= d;
            steer += diff;
            count++;
        }
    }
    if (count > 0) steer /= (float)count;

    if (vectorLength(steer) > 0)
    {
        steer = normalize(steer) * max_speed;
        steer -= m_velocity;
        if (vectorLength(steer) > max_force)
            steer = normalize(steer) * max_force;
    }

    return steer;
}

sf::Vector2f Boid::align(const std::vector<Boid>& boids)
{
    float neighbor_dist = 50.0f;
    sf::Vector2f sum(0, 0);
    int count = 0;

    for (const auto& other : boids)
    {
        float d = distance(m_position, other.m_position);
        if ((d > 0) && (d < neighbor_dist))
        {
            sum += other.m_velocity;
            count++;
        }
    }

    if (count > 0)
    {
        sum /= (float)count;
        sum = normalize(sum) * max_speed;
        sf::Vector2f steer = sum - m_velocity;
        if (vectorLength(steer) > max_force) steer = normalize(steer) * max_force;
        return steer;
    }

    return sf::Vector2f(0, 0);
}

sf::Vector2f Boid::cohere(const std::vector<Boid>& boids)
{
    float neighbor_dist = 50.0f;
    sf::Vector2f sum(0, 0);
    int count = 0;

    for (const auto& other : boids)
    {
        float d = distance(m_position, other.m_position);
        if ((d > 0) && (d < neighbor_dist))
        {
            sum += other.m_position;
            count++;
        }
    }

    if (count > 0)
    {
        sum /= (float)count;
        return seek(sum);
    }

    return sf::Vector2f(0, 0);
}

void Boid::flock(const std::vector<Boid>& boids)
{
    sf::Vector2f sep = separate(boids);
    sf::Vector2f ali = align(boids);
    sf::Vector2f coh = cohere(boids);

    sep *= 1.5f;
    ali *= 1.0f;
    coh *= 1.0f;

    applyForce(sep);
    applyForce(ali);
    applyForce(coh);
}

void Boid::update()
{
    if (vectorLength(m_velocity) > max_speed)
        m_velocity = normalize(m_velocity) * max_speed;
    m_position += m_velocity;

    // 속도 방향으로 보이드의 회전
    float angle = atan2(m_velocity.y, m_velocity.x) * 180 / 3.141592 + 90;
    m_shape.setRotation(angle);
    m_shape.setPosition(m_position);
}

void Boid::borders(int width, int height)
{
    if (m_position.x < 0) m_position.x = width;
    if (m_position.y < 0) m_position.y = height;
    if (m_position.x > width) m_position.x = 0;
    if (m_position.y > height) m_position.y = 0;
}