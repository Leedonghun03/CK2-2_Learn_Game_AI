#include "Graph.h"

void Graph::AddWaypoint(const sf::Vector2f& pos)
{
	m_Waypoints.push_back({ pos, {} });
}

void Graph::AddConnection(int from, int to)
{
	if (from >= m_Waypoints.size() || to >= m_Waypoints.size())
		return;

	m_Waypoints[from].connections.push_back(to);
	m_Waypoints[to].connections.push_back(from);
}

void Graph::Draw(sf::RenderWindow& window)
{
	for (const auto& wp : m_Waypoints)
	{
		for (int conn_idx : wp.connections)
		{
			sf::Vertex line[] = {
				sf::Vertex(wp.Position, sf::Color(100, 100, 100)),
				sf::Vertex(m_Waypoints[conn_idx].Position, sf::Color(100, 100, 100)) };

			window.draw(line, 2, sf::Lines);
		}
	}

	for (const auto& wp : m_Waypoints)
	{
		sf::CircleShape shape(8.0f);
		shape.setOrigin(8.0f, 8.0f);
		shape.setPosition(wp.Position);
		shape.setFillColor(sf::Color::Cyan);
		window.draw(shape);
	}
}

int Graph::GetClosestWaypoint(const sf::Vector2f& pos)
{
	float minDistanceSq = std::numeric_limits<float>::max();
	int closestIndex = -1;

	for (int i = 0; i < m_Waypoints.size(); ++i)
	{
		sf::Vector2f diff = m_Waypoints[i].Position - pos;
		float distSq = diff.x * diff.x + diff.y * diff.y;

		if (distSq < minDistanceSq)
		{
			minDistanceSq = distSq;
			closestIndex = i;
		}
	}

	return closestIndex;
}