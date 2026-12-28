#include <maze/maze_core.h>

Maze::Maze(int y, int x) : map_(std::make_unique<Map>(y, x)) {

}

Maze::~Maze() {
	map_.reset();
}

void Maze::setPoint(Point point, int type) {
	(*map_)[point] = type;
}

void Maze::setPoint(int y, int x, int type) {
	(*map_)[y][x] = type;
}

void Maze::resize(int y, int x) {
	map_.reset();

	map_ = std::make_unique<Map>(y, x);
}

std::vector<Point> RegularMaze::findPath(Point pBegin, Point pEnd, Pathfinding find) {
	return find(*map_, pBegin, pEnd);
}

RegularMaze::RegularMaze(int y, int x) : Maze(y, x) {

}