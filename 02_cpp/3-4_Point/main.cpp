#include <iostream>
using namespace std;

class Point {
public:
	int x, y;
	Point();
	Point(int a, int b);
	int getSize();
};

Point::Point() : Point(0, 0) {}
Point::Point(int a, int b) : x(a), y(b) {}

int Point::getSize() {
	return x * y;
}

int main() {
	Point pt1;
	cout << "Size : " << pt1.getSize() << endl;
	Point pt2(4, 5);
	cout << "Size : " << pt2.getSize() << endl;
}
