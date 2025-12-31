#pragma once

enum class CellState
{
	Empty,
	Wall,
	Mud,
	Mountain,
	Start,
	End,
	Visited,
	Frontier,
	Path
};

// 그리드 셀의 크기 (픽셀 단위)
const int CELL_SIZE = 20;

// 그리드의 너비와 높이 (셀 개수 단위)
const int GRID_WIDTH = 40;
const int GRID_HEIGHT = 30;

// 화면 크기
const int SCREEN_WIDTH = GRID_WIDTH * CELL_SIZE;
const int SCREEN_HEIGHT = GRID_HEIGHT * CELL_SIZE;

// 그리드 상의 위치를 나타내는 구조체
struct Point
{
	int x, y;

	// map의 키로 사용하기 위한 비교 연산자들
	bool operator<(const Point& other) const
	{
		if (y < other.y) return true;
		if (y > other.y)return false;
		return x < other.x;
	}

	bool operator==(const Point & other) const
	{
		return x == other.x && y == other.y;
	}
};