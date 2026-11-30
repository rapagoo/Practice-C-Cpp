#include <iostream>
#include "rectangle.h"
using namespace std;

int main() {
	Rectangle rect;
	rect.setWidth(3);
	rect.setHeight(5);
	cout << "Area of rectangle is : " << rect.getArea() << endl;
}