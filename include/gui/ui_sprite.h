#pragma once
#include <easyx.h>

#include <string>

class Sprite {
public:
	Sprite(std::string img_name, int y = 0, int x = 0);
	~Sprite();

	void draw(int y, int x);
	void draw(int y, int x, int w, int h);

	int getWidth(void);
	int getHeight(void);

	void resize(int newWidth, int newHeight);

	bool isLoaded(void);
private:
	IMAGE img_;
	int status = -1;
};
