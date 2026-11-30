#pragma once
class Rectangle {
private:
	int width;
	int height;
public:
	Rectangle();
	Rectangle(int w, int h);
	double getArea();
	void setWidth(int w);
	void setHeight(int h);
};