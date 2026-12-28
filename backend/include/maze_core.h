#pragma once
#include <vector>

struct Point {
	int x;
	int y;
};

// 寻路算法函数类型
typedef std::vector<Point> Pathfinding(int** map, int row, int col, Point pBegin, Point pEnd);

// 迷宫地图类
class Maze {
public:
	Maze(int y, int x);
	~Maze();

	void setPoint(int y, int x, int type);
	void resize(int y, int x);
protected:
	void destroyMap(void);
	int** map_ = nullptr;
	int row_ = 0;
	int col_ = 0;
};

// 常规迷宫类
class RegularMaze : public Maze {
public:
	std::vector<Point> findPath(Point pBegin, Point pEnd, Pathfinding find);
};
