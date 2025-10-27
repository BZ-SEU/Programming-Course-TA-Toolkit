#include <iostream>
using namespace std;
int main() {
	int a, b, c;
	cin >> a >> b >> c;
	if (a == b && b == c) {
		cout << "三个数都相等" << endl;
	}
	else if (a == b) {
		cout << "1，2相等" << endl;
	}
	else if (a == c) {
		cout << "1，3相等" << endl;
	}
	else if (b == c) {
		cout << "2，3相等" << endl;
	}
	else {
		cout << "三个数都不相等" << endl;
	}

	return 0;
}