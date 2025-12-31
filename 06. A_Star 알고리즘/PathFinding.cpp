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

bool PathFinding::BFS(Grid& grid, Point start, Point end, 
					  map<Point, Point>& came_from, queue<Point>& frontier)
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

bool PathFinding::Dijkstra(Grid& grid, Point start, Point end,
						   map<Point, Point>& came_from, map<Point, int>& cost_so_far,
						   priority_queue<Node, vector<Node>, greater<Node>>& frontier)
{
	// 1. 우선 순위 큐가 비어있는 경우 : 초기화
	if (frontier.empty())
	{
		frontier.push({ start, 0 });
		came_from[start] = start;
		cost_so_far[start] = 0;
	}

	if (!frontier.empty())
	{
		Node current_node = frontier.top();
		frontier.pop();
		Point Current = current_node.pos;

		// 타겟을 찾은 경우
		if (Current == end)
		{
			ReconStructPath(grid, came_from, start, end);
			return true;
		}

		// 현재 노드를 방문했다고 표기
		if (grid.Cells[Current.y][Current.x].State != CellState::Start)
			grid.Cells[Current.y][Current.x].State = CellState::Visited;

		// 2. 이웃노드 방문 : 에지완화 알고리즘 적용
		for (Point Neighbor : grid.GetNeighbors(Current))
		{
			int NewCost = cost_so_far[Current] + grid.Cells[Neighbor.y][Neighbor.x].Cost;

			if (cost_so_far.find(Neighbor) == cost_so_far.end() || NewCost < cost_so_far[Neighbor])
			{
				cost_so_far[Neighbor] = NewCost;
				frontier.push({ Neighbor, NewCost });
				came_from[Neighbor] = Current;

				if (grid.Cells[Neighbor.y][Neighbor.x].State != CellState::End)
					grid.Cells[Neighbor.y][Neighbor.x].State = CellState::Frontier;
			}
		}
	}
	
	return false;
}

bool PathFinding::AStar(Grid& grid, Point start, Point end, map<Point, Point>& came_from, map<Point, int>& cost_so_far, priority_queue<Node, vector<Node>, greater<Node>>& frontier)
{
	// --- [Dijkstar] 알고리즘과 동일한 코드 ---
	// int f_cost = new_cost + Heruristic(neighbor, end); // f(n) = g(n) + h(n)
	// frontier.push({ neighbor, f_cost });
	// 위의 두 코드만 들어갔을 뿐 나머지는 동일하다

	if (frontier.empty())
	{
		frontier.push({ start, 0 });
		came_from[start] = start;
		cost_so_far[start] = 0;
	}

	if (!frontier.empty())
	{
		Node current_node = frontier.top();
		frontier.pop();
		Point Current = current_node.pos;

		if (Current == end)
		{
			ReconStructPath(grid, came_from, start, end);
			return true;
		}

		if (grid.Cells[Current.y][Current.x].State != CellState::Start)
			grid.Cells[Current.y][Current.x].State = CellState::Visited;

		for (Point neighbor : grid.GetNeighbors(Current))
		{
			int new_cost = cost_so_far[Current] + grid.Cells[neighbor.y][neighbor.x].Cost;
			if (cost_so_far.find(neighbor) == cost_so_far.end() || new_cost < cost_so_far[neighbor])
			{
				cost_so_far[neighbor] = new_cost;
				int f_cost = new_cost + Heruristic(neighbor, end); // f(n) = g(n) + h(n)
				frontier.push({ neighbor, f_cost });
				came_from[neighbor] = Current;

				if (grid.Cells[neighbor.y][neighbor.x].State != CellState::End)
					grid.Cells[neighbor.y][neighbor.x].State = CellState::Frontier;

			}
		}
	}

	return false;
}
