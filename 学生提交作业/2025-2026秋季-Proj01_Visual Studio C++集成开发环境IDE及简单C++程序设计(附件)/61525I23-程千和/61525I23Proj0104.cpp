#include <iostream>
using namespace std;
int main() {
	int x, y;
	cout << "Input x,y";
	cin >> x >> y;
	if (x > y) {
		cout << "The second integer is smaller, with a value of " << y;
	}
	else {
		cout << "The first integer is smaller, with a value of " << x;
	}//the case of equal numbers isn't considered in the example.
	return 0;
}