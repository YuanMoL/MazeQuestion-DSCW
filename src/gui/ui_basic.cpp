#include <gui/ui_basic.h>

int Rect::bottom(void) const {
	return y + h;
}

int Rect::right(void) const {
	return x + w;
}

bool Rect::contain(int y, int x) {
	return y > this->y && y < bottom() && x > this->x && x < right();
}

bool Rect::intersects(Rect& other) {
	return y < other.bottom() && bottom() > other.y && x < other.right() && right() > other.x;
}