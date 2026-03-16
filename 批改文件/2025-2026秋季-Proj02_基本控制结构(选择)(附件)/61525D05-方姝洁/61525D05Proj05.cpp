#include<iostream>
using namespace std;

int main() {
	int num;
	cout << "key in please:" << endl;
	cin >> num;
	switch (num) {
		case(1):
			cout << "Alpha";
			break;
		case(2):
			cout << "Beta";
			break;
		case(3):
			cout << "Gamma";
			break;
		default:
			cout << "Delta";
	}
}