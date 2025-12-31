#pragma once

#include <iostream>
#include <map>
#include <queue>

#include "Grid.h"

using namespace std;

struct Node
{
	Point pos;
	int cost;

	bool operator>(const Node& other) const
	{
		return cost > other.cost;
	}
};

class PathFinding
{
	// 경로 재구성 함수
	static void ReconStructPath(Grid& grid, map<Point, Point>& came_from, Point start, Point end);

	static int Heruristic(Point a, Point b)
	{
		return std::abs(a.x - b.x) + std::abs(a.y - b.y);
	}

public:
	static bool BFS(Grid& grid, Point start, Point end, 
					map<Point, Point>& came_from, queue<Point>& frontier);
	
	static bool Dijkstra(Grid& grid, Point start, Point end,							// 부모노드 지장
						 map<Point, Point>& came_from, map<Point, int>& cost_so_far,	// 시작 노드에서 현재 노드까지의 총 비용
						 priority_queue<Node, vector<Node>, greater<Node>>& frontier);

	static bool AStar(Grid& grid, Point start, Point end,							// 부모노드 지장
					  map<Point, Point>& came_from, map<Point, int>& cost_so_far,	// 시작 노드에서 현재 노드까지의 총 비용
					  priority_queue<Node, vector<Node>, greater<Node>>& frontier);
};

