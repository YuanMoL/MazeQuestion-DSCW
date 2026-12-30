#include <maze/maze_core.h>

Point Point::operator+(const Point& right) const {
	return { y + right.y,x + right.x };
}

Point Point::operator-(const Point& right) const {
	return { y - right.y,x - right.x };
}

Point& Point::operator=(const Point& right) {
	y = right.y;
	x = right.x;
	return *this;
}

bool Point::operator==(const Point& right) const {
	return y == right.y && x == right.x;
}

bool Point::between(int top, int bottom, int left, int right) {
	return y > top && y < bottom && x > left && x < right;
}
