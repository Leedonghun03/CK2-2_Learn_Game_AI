#pragma once
#include "Graph.h"
#include <vector>
#include <functional>

struct AStarNode
{
	int WaypointIndex;
	int ParentIndex;
	float gCost;
	float hCost;

	float fCost() const { return gCost + hCost; }

	bool operator>(const AStarNode& other) const { return fCost() > other.fCost(); }
};

class AStar
{
public:
	std::vector<int> FindPath(Graph& graph, int start, int end);

private:
	float Heuristic(const sf::Vector2f& a, const sf::Vector2f& b);
	std::vector<int> ReconstructPath(const std::vector<AStarNode>& cameFrom, int current);
};

