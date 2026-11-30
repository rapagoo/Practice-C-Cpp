#include <iostream> 
#include "Circle.h"
using namespace std;

int main() {
	Circle donut; // 매개 변수 없는 생성자 호출
	double area = donut.getArea();
	cout << "Area of donut is : " << area << endl;

	Circle pizza(30); // 매개 변수 있는 생성자 호출
	area = pizza.getArea();
	cout << "Area of pizza is : " << area << endl;
}
