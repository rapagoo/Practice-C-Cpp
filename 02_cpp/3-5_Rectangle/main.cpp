#include <iostream>
using namespace std;

class Rectangle {
private:
	int width, height;
public:
	Rectangle();
	Rectangle(int, int);
	Rectangle(int);
	~Rectangle();
	bool isSquare() const;
	void setWidth(int);
	void setHeight(int);
};

Rectangle::Rectangle() : Rectangle(1, 1) {}
Rectangle::Rectangle(int w, int h) : width(w), height(h) {}
Rectangle::Rectangle(int n) : Rectangle(n, n) {}
Rectangle::~Rectangle() {
	cout << "Width : " << width << " ,height : " << height << " Destroyed" << endl;
}
bool Rectangle::isSquare() const {
	if (width == height) return true;
	else return false;
}

void Rectangle::setWidth(int w) {
	width = w;
}

void Rectangle::setHeight(int h) {
	height = h;
}


int main() {
	Rectangle rect1;
	Rectangle rect2(3, 5);
	Rectangle rect3(3);

	if (rect1.isSquare()) cout << "rect1 is Square." << endl;
	if (rect2.isSquare()) cout << "rect2 is Square." << endl;
	if (rect3.isSquare()) cout << "rect3 is Square." << endl;

	rect2.setWidth(10);
	rect2.setHeight(10);

	if (rect2.isSquare()) cout << "rect2 is Square." << endl;

	return 0;
}