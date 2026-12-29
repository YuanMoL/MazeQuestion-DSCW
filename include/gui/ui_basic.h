#pragma once

struct Rect {
	int y, x;
	int h, w;

	int bottom(void) const;
	int right(void) const;

	bool contain(int y, int x);
	bool intersects(Rect& other);
};
