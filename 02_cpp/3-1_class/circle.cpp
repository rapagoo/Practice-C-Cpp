#include "circle.h"

double Circle::getArea() {
	return 3.14 * radius * radius;
}
Circle::Circle() {
	radius = 0;
}
Circle::Circle(int r) {
	radius = r;
}
int Circle::getRadius() {
	return radius;
}
void Circle::setRadius(int r) {
	radius = r;
}