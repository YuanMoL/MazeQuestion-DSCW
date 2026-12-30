#pragma once
#include <vector>
#include <memory>

// 坐标点结构体
struct Point {
	int y;
	int x;

	Point& operator=(const Point& right);

	Point operator+(const Point& right) const;
	Point operator-(const Point& right) const;

	bool operator==(const Point& right) const;

	bool between(int top, int bottom, int left, int right);
};

//  地图 RAII 类
struct Map {
public:
	Map(int row, int col);
	Map(Map& map, bool copyValue);
	~Map();

	int* const operator[](unsigned int index);
	int& const operator[](Point point);
	int getRow(void);
	int getCol(void);

	void clear();
private:
	int** map_ = nullptr;
	int row_ = 0;
	int col_ = 0;
};

// 寻路算法函数类型
typedef std::vector<Point> (*Pathfinding)(Map& map, Point pBegin, Point pEnd);
typedef bool (*Traversing)(Map& map, Point pBegin, Point pEnd, std::vector<std::vector<Point>>& paths);


// 迷宫地图类
class Maze {
public:
	Maze(int y, int x);
	~Maze();

	void setPoint(int y, int x, int type);
	void setPoint(Point point, int type);
	void resize(int y, int x);

	Map* getMap(void);
protected:
	std::unique_ptr<Map> map_;
};

// 常规迷宫类
class RegularMaze : public Maze {
public:
	RegularMaze(int y, int x);

	std::vector<Point> findPath(Point pBegin, Point pEnd, Pathfinding find);
	bool findAllPath(Point pBegin, Point pEnd, Traversing traversing, std::vector<std::vector<Point>>& paths);
};

std::vector<Point> regularDFS_pf(Map& map, Point pBegin, Point pEnd);
std::vector<Point> regularBFS_pf(Map& map, Point pBegin, Point pEnd);
std::vector<Point> regularAstar_pf(Map& map, Point pBegin, Point pEnd);

bool regularDFS_tvs(Map& map, Point pBegin, Point pEnd, std::vector<std::vector<Point>>& paths);