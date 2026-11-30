#include <iostream>
using namespace std;

int main() {
	/*
	int width, height;
	cout << "Enter width and height: ";
	cin >> width >> height;
	int area = width * height;
	cout << "area is: " << area << "\n";
	*/

	cout << "Enter the address: ";
	char address[100];
	cin.getline(address, 100, '\n');
	cout << "The address is: " << address << "\n";
	return 0;
} 