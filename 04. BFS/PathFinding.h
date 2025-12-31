#pragma once

#include <iostream>
#include <map>
#include <queue>

#include "Grid.h"

using namespace std;

class PathFinding
{
	// 경로 재구성 함수
	static void ReconStructPath(Grid& grid, map<Point, Point>& came_from, Point start, Point end);

public:
	static bool BFS(Grid& grid, Point start, Point end, map<Point, Point>& came_from, queue<Point>& frontier);
};

