#include "Grid.h"

Grid::Grid()
{
	Cells.resize(GRID_HEIGHT, std::vector<Cell>(GRID_WIDTH));

	for (int y = 0; y < GRID_HEIGHT; ++y)
	{
		for (int x = 0; x < GRID_WIDTH; ++x)
		{
			Cells[y][x].Shape.setSize(sf::Vector2f(CELL_SIZE - 1, CELL_SIZE - 1));
			Cells[y][x].Shape.setPosition(x * CELL_SIZE, y * CELL_SIZE);
			Cells[y][x].Shape.setOutlineThickness(1);
			Cells[y][x].Shape.setOutlineColor(sf::Color(200, 200, 200));
		}
	}
}

// Grid draw 과정에서 cell의 속성에 따라 color 변경
void Grid::UpdateCellColor(int x, int y)
{
	switch (Cells[y][x].State)
	{
	case CellState::Empty :
		Cells[y][x].Shape.setFillColor(sf::Color::White);
		break;

	case CellState::Wall: 
		Cells[y][x].Shape.setFillColor(sf::Color::Black);
		break;

	case CellState::Mud:
		Cells[y][x].Shape.setFillColor(sf::Color(111, 79, 40));
		break;

	case CellState::Mountain:
		Cells[y][x].Shape.setFillColor(sf::Color(52, 83, 66));
		break;

	case CellState::Start: 
		Cells[y][x].Shape.setFillColor(sf::Color::Green); 
		break;

	case CellState::End:
		Cells[y][x].Shape.setFillColor(sf::Color::Red);
		break;

	case CellState::Visited:
		Cells[y][x].Shape.setFillColor(sf::Color(173, 216, 230));
		break;

	case CellState::Frontier:
		Cells[y][x].Shape.setFillColor(sf::Color(216, 191, 216));
		break;

	case CellState::Path:
		Cells[y][x].Shape.setFillColor(sf::Color::Yellow);
		break;
	}
}

// Grid cell의 속성을 모두 empty로 초기화
void Grid::ResetSearch()
{
	for (int y = 0; y < GRID_HEIGHT; ++y)
	{
		for (int x = 0; x < GRID_WIDTH; ++x)
		{
			if (Cells[y][x].State == CellState::Visited ||
				Cells[y][x].State == CellState::Frontier ||
				Cells[y][x].State == CellState::Path)
			{
				Cells[y][x].State == CellState::Empty;
			}
		}
	}
}

// Grid cell의 속성을 초기화
void Grid::ClearAll()
{
	for (int y = 0; y < GRID_HEIGHT; ++y)
	{
		for (int x = 0; x < GRID_WIDTH; ++x)
		{
			Cells[y][x].State = CellState::Empty;
		}
	}

	StartPoint = { -1, -1 };
	EndPoint = { -1, -1 };
}

void Grid::ClearPath()
{
	for (int y = 0; y < GRID_HEIGHT; ++y)
	{
		for (int x = 0; x < GRID_WIDTH; ++x)
		{
			if (Cells[y][x].State == CellState::Start ||
				Cells[y][x].State == CellState::End)
				continue;

			Cells[y][x].State = CellState::Empty;
		}
	}
}

// 현재 노드와 연결된 이웃 노드들 중 이동 가능한 노드들을 return
vector<Point> Grid::GetNeighbors(Point p)
{
	vector<Point> neighbors;

	int dx[] = { 0, 0, 1, -1 };
	int dy[] = { 1, -1, 0, 0 };

	for (int i = 0; i < 4; ++i)
	{
		Point neighbor = { p.x + dx[i], p.y + dy[i] };

		if (isValid(neighbor) && Cells[neighbor.y][neighbor.x].State != CellState::Wall)
			neighbors.push_back(neighbor);
	}

	return neighbors;
}

// 모든 그리드 셀들을 draw
void Grid::Draw(sf::RenderWindow& window)
{
	for (int y = 0; y < GRID_HEIGHT; ++y)
	{
		for (int x = 0; x < GRID_WIDTH; ++x)
		{
			UpdateCellColor(x, y);
			window.draw(Cells[y][x].Shape);
		}
	}
}
