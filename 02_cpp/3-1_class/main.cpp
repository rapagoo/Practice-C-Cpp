#include <iostream>
#include "circle.h"
using namespace std;

int main() {
	Circle donut(1);
	cout << "size of donut is : " << sizeof(donut) << endl;
	double area = donut.getArea();
	cout << "Area of donut is : " << area << endl;

	donut.setRadius(10);
	area = donut.getArea();
	cout << "Area of donut is : " << area << endl;

	Circle pizza(30);
	area = pizza.getArea();
	cout << "Area of pizza is : " << area << endl;

	pizza.setRadius(1);
	area = pizza.getArea();
	cout << "Area of pizza is : " << area << endl;
	cout << "Radius of pizza is : " << pizza.getRadius() << endl;

	return 0;
}