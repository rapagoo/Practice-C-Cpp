#include <iostream>
#include <string>
using namespace std;

int main() {
	string song("Falling in love with you");
	string elvis("Elvis Presley");
	string singer;

	cout << "Guess the Singer - " + song;
	cout << "(Hint: The first letter is: " << elvis[0] << ") : ";

	getline(cin, singer);
	if (singer == elvis)
		cout << "Correct!";
	else
		cout << "You are wrong. The answer is " + elvis + "." << "\n";
	return 0;
}