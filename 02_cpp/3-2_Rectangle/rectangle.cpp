#include "rectangle.h"

Rectangle::Rectangle() {
	width = 0;
	height = 0;
}

Rectangle::Rectangle(int w, int h) {
	width = w;
	height = h;
}

double Rectangle::getArea() {
	return width * height;
}

void Rectangle::setWidth(int w)
{
	width = w;
}

void Rectangle::setHeight(int h)
{
	height = h;
}
