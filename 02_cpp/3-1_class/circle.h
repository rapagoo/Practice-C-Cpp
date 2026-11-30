#pragma once
class Circle {
private:
	int radius;
	double a;
public:
	Circle();
	Circle(int r);
	double getArea();
	int getRadius();
	void setRadius(int);
};