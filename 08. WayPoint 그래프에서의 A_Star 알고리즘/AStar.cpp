#include "AStar.h"
#include <queue>

std::vector<int> AStar::FindPath(Graph& graph, int start, int end)
{
	// 아직 경로가 확정되지 않은 노드의 집합
	std::priority_queue<AStarNode, std::vector<AStarNode>, std::greater<AStarNode>> openSet;
	std::vector<AStarNode> cameFrom; // Closed Set 및 확정 경로 집합
	std::vector<float> gCost(graph.m_Waypoints.size(), std::numeric_limits<float>::max());
	gCost[start] = 0;
	openSet.push({ start,
				   -1,
				   0.f,
				   Heuristic(graph.m_Waypoints[start].Position,graph.m_Waypoints[end].Position) });

	// 메인 루프
	while (!openSet.empty())
	{
		AStarNode current = openSet.top();
		openSet.pop();
		cameFrom.push_back(current); // 현재 노드를 closed list에 추가 -> path에 추가

		if (current.WaypointIndex == end) // 목표 도달 시 경로 반환
		{
			return ReconstructPath(cameFrom, current.WaypointIndex);
		}

		for (int neighborIndex : graph.m_Waypoints[current.WaypointIndex].connections)
		{
			// 이미 더 나은 경로가 있는지 확인
			bool inCameFrom = false;
			for (const auto& node : cameFrom)
			{
				if (node.WaypointIndex == neighborIndex)
				{
					inCameFrom = true;
					break;
				}
			}
			if (inCameFrom) continue;

			float tentative_gCost = current.gCost + Heuristic(graph.m_Waypoints[current.WaypointIndex].Position, graph.m_Waypoints[neighborIndex].Position);
			if (tentative_gCost < gCost[neighborIndex])
			{
				gCost[neighborIndex] = tentative_gCost;
				float h = Heuristic(graph.m_Waypoints[neighborIndex].Position, graph.m_Waypoints[end].Position);
				openSet.push({ neighborIndex, current.WaypointIndex, tentative_gCost, h });
			}
		}
	}

	return {}; // 경로 못 찾은 경우
}

float AStar::Heuristic(const sf::Vector2f& a, const sf::Vector2f& b)
{
	sf::Vector2f diff = a - b;
	return std::sqrt(diff.x * diff.x + diff.y * diff.y);
}

std::vector<int> AStar::ReconstructPath(const std::vector<AStarNode>& cameFrom, int current)
{
	std::vector<int> total_path;
	total_path.push_back(current);

	while (current != -1)
	{
		bool found = false;

		for (const auto& node : cameFrom)
		{
			if (node.WaypointIndex == current)
			{
				current = node.ParentIndex;
				if (current != -1) total_path.push_back(current);
				found = true;
				break;
			}
		}

		if (!found) break;
	}

	std::reverse(total_path.begin(), total_path.end());
	return total_path;
}
