#include <maze_core.h>

Maze::Maze(int y, int x) {
	resize(y, x);
}

Maze::~Maze() {
	destroyMap();
}

void Maze::resize(int y, int x) {
	destroyMap();

	row_ = y;
	col_ = x;

	map_ = new int* [row_];
	map_[0] = new int;
	*map_[0] = row_;
	for (int i = 0; i < row_; ++i)
		map_[i] = new int[col_];
}

void Maze::destroyMap(void) {
	if (map_ != nullptr) {
		for (int i = 0; i < row_; ++i)
			delete map_[i];
		delete map_;
	}

	map_ = nullptr;
	row_ = 0;
	col_ = 0;
}

std::vector<Point> RegularMaze::findPath(Point pBegin, Point pEnd, Pathfinding find) {
	return find(map_, row_, col_, pBegin, pEnd);
}