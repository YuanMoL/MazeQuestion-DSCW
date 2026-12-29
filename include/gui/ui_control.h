#pragma once
#include <gui/ui_basic.h>

class Control {
public:
	Control(int y, int x, int h, int w);
	~Control();

	virtual void draw(void) = 0;
protected:
	Rect rect_;
};
