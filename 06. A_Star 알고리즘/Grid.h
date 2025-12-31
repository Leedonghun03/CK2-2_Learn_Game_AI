#pragma once

#include <SFML/Graphics.hpp>
#include <vector>

#include "init.h"

using namespace std;

// 각 셀의 정보를 담는 구조체
struct Cell
{
	sf::RectangleShape Shape;
	CellState State = CellState::Empty;
	int Cost = 1;
};

class Grid
{
public:
	vector<vector<Cell>> Cells;
	Point StartPoint = { -1, -1 };
	Point EndPoint = { -1, -1 };

	Grid();
	void UpdateCellColor(int x, int y);
	void ResetSearch();
	void ClearAll();
	void ClearPath();
	vector<Point> GetNeighbors(Point p);
	void Draw(sf::RenderWindow& window);

	bool isValid(Point p) { return p.x >= 0 && p.x < GRID_WIDTH && p.y >= 0 && p.y < GRID_HEIGHT; }
};