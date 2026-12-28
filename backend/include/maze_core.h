#pragma once
#include <vector>
#include <memory>

struct Point {
	int x;
	int y;
};

//  地图 RAII 类
struct Map {
public:
	Map(int y, int x);
	Map(Map& map, bool copyValue);
	~Map();

	int* const operator[](unsigned int index);
	int getRow(void);
	int getCol(void);
private:
	int** map_ = nullptr;
	int row_ = 0;
	int col_ = 0;
};

// 寻路算法函数类型
typedef std::vector<Point> Pathfinding(Map& map, Point pBegin, Point pEnd);

// 迷宫地图类
class Maze {
public:
	Maze(int y, int x);
	~Maze();

	void setPoint(int y, int x, int type);
	void resize(int y, int x);
protected:
	std::unique_ptr<Map> map_;
};

// 常规迷宫类
class RegularMaze : public Maze {
public:
	std::vector<Point> findPath(Point pBegin, Point pEnd, Pathfinding find);
};

Pathfinding regularDFS;
Pathfinding regularBFS;
Pathfinding regularAstar;