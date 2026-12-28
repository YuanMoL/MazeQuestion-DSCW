#include <gui/ui_sprite.h>

Sprite::Sprite(std::string name, int y, int x) {
	status = loadimage(&img_, name.c_str(), x, y);
}

Sprite::~Sprite() {

}

void Sprite::draw(int y, int x) {
	putimage(x, y, &img_);
}

void Sprite::draw(int y, int x, int w, int h) {
	putimage(x, y, w, h, &img_, 0, 0);
}

int Sprite::getWidth(void) {
	return img_.getwidth();
}

int Sprite::getHeight(void) {
	return img_.getheight();
}

void Sprite::resize(int newWidth, int newHeight) {
	Resize(&img_, newWidth, newHeight);
}

bool Sprite::isLoaded(void) {
	return status == 0;
}