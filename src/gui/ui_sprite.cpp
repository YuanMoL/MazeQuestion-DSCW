#include <gui/ui_sprite.h>

Image::Image(std::string path) : path_(path) {
	if (load() == 0) {
		ph = img_->getheight();
		pw = img_->getwidth();
	}

	unload();
}

Image::Image(const Image& img) : path_(img.getPath()) {
	if (load() == 0) {
		ph = img_->getheight();
		pw = img_->getwidth();
	}

	unload();
}

Image::~Image() {
	unload();
}

bool Image::load(int y, int x) {
	img_ = std::make_unique<IMAGE>();
	status_ = loadimage(img_.get(), path_.c_str(), y, x);
	if (status_ != 0) img_.reset();
	return status_;
}

void Image::unload(void) {
	img_.reset();
}

bool Image::isLoaded(void) {
	return status_ == 0;
}

void Image::draw(int y, int x) {
	putimage(x, y, img_.get());
}

void Image::draw(int y, int x, int w, int h) {
	putimage(x, y, w, h, img_.get(), 0, 0);
}

int Image::getWidth(void) {
	return img_->getwidth();
}

int Image::getHeight(void) {
	return img_->getheight();
}

int Image::getOriginWidth(void) {
	return pw;
}

int Image::getOriginHeight(void) {
	return ph;
}

std::string Image::getPath(void) const {
	return path_;
}

void Image::resize(int newWidth, int newHeight) {
	Resize(img_.get(), newWidth, newHeight);
}

Sprite::Sprite(Image img, Rect rect) : img_(img) {
	rect_ = rect;
}

Sprite::~Sprite() {

}
