#include "Circle.h"
#include <iostream>
using namespace std;
Circle::Circle() {
	radius = 1;
	cout << "Radius : " << radius << " Circle Created" << endl;
}

Circle::Circle(int r) {
	radius = r;
	cout << "Radius : " << radius << " Circle Created" << endl;
}

double Circle::getArea() {
	return 3.14 * radius * radius;
}