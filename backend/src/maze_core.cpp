#include <maze_core.h>

Maze::Maze(int y, int x) : map_(std::make_unique<Map>(y, x)) {

}

Maze::~Maze() {
	map_.reset();
}

void Maze::resize(int y, int x) {
	map_.reset();

	map_ = std::make_unique<Map>(y, x);
}

std::vector<Point> RegularMaze::findPath(Point pBegin, Point pEnd, Pathfinding find) {
	return find(*map_, pBegin, pEnd);
}