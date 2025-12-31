#pragma once

#include <SFML/System/Vector2.hpp>
#include <vector>

struct WayPoint
{
	sf::Vector2f Position;			// 노드 위치
	std::vector<int> connections;   // 엣지 정보
};