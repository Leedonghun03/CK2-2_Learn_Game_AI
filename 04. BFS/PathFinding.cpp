#include "PathFinding.h"

void PathFinding::ReconStructPath(Grid& grid, map<Point, Point>& came_from, Point start, Point end)
{
	Point current = end;

	while (!(current == start))
	{
		current = came_from[current];

		if (!(current == start))
			grid.Cells[current.y][current.x].State = CellState::Path;
	}
}

bool PathFinding::BFS(Grid& grid, Point start, Point end, map<Point, Point>& came_from, queue<Point>& frontier)
{
	// 1. 시작 - 초기화
	if (frontier.empty())
	{
		frontier.push(start);
		came_from[start] = start;
	}

	// 탐색 진행 중이면 - step by step 실행
	if (!frontier.empty())
	{
		Point current = frontier.front();
		frontier.pop();

		// 목적지에 도착하면 탐색 종료
		if (current == end)
		{
			ReconStructPath(grid, came_from, start, end);
			return true;
		}

		// 2. 인접한 노드 중 방문하지 않은 노드를 큐에 추가
		for (Point neighbor : grid.GetNeighbors(current))
		{
			if (came_from.find(neighbor) == came_from.end())
			{
				came_from[neighbor] = current;
				frontier.push(neighbor);

				if (grid.Cells[neighbor.y][neighbor.x].State != CellState::End)
					grid.Cells[neighbor.y][neighbor.x].State = CellState::Frontier;
			}

		}

		// 현재 노드를 방문했다고 표시
		if (grid.Cells[current.y][current.x].State != CellState::Start)
			grid.Cells[current.y][current.x].State = CellState::Visited;
	}

	return false;
}
