#pragma once
#include <easyx.h>
#include <gui/ui_basic.h>

#include <string>
#include <memory>

class Image {
public:
	Image(std::string img_path);
	Image(const Image& img);
	~Image();

	bool load(int y = 0, int x = 0);
	void unload(void);
	bool isLoaded(void);

	void draw(int y, int x);
	void draw(int y, int x, int w, int h);

	int getWidth(void);
	int getHeight(void);

	int getOriginWidth(void);
	int getOriginHeight(void);

	std::string getPath(void) const;

	void resize(int newWidth, int newHeight);
private:
	const std::string path_;
	std::unique_ptr<IMAGE> img_;
	int ph, pw;
	int status_ = -1;
};

class Sprite {
public:
	Sprite(Image img, Rect rect);
	~Sprite();
private:
	Rect rect_;
	Image img_;
};
