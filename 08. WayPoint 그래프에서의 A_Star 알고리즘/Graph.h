#pragma once

#include "Waypoint.h"
#include <SFML/Graphics.hpp>

class Graph
{
public:
	std::vector<WayPoint> m_Waypoints;

	void AddWaypoint(const sf::Vector2f& pos);
	void AddConnection(int from, int to);
	void Draw(sf::RenderWindow& window);
	int GetClosestWaypoint(const sf::Vector2f& pos);
};

