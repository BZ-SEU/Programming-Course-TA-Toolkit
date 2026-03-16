#include <iostream>
using namespace std;
int main() {
	int a, b, d;
	char c;
	cin >> a >> c >> b;
	switch (c) {
	case '+':
		d = a + b;
		if (a > 0 && b > 0) {
			cout << a << '+' << b << '=' << d;
		}
		else if (a < 0) {
			cout << "(" << a << ")" << "+" << b << "=" << d;
		}
		else {
			cout << a << "+" << "(" << b << ")=" << d;
		}
		break;
	case '-':
		d = a - b;
		if (a > 0 && b > 0) {
			cout << a << '-' << b << '=' << d;
		}
		else if (a < 0) {
			cout << "(" << a << ")" << "-" << b << "=" << d;
		}
		else {
			cout << a << "-" << "(" << b << ")=" << d;
		}
		break;
	case '*':
		d = a * b;
		if (a > 0 && b > 0) {
			cout << a << '*' << b << '=' << d;
		}
		else if (a < 0) {
			cout << "(" << a << ")" << "*" << b << "=" << d;
		}
		else {
			cout << a << "*" << "(" << b << ")=" << d;
		}
		break;
	case '/':
		if (b == 0) {
			cout << "除数不能为0" << endl;
		}
		else {
			d = a / b;
			if (a > 0 && b > 0) {
				cout << a << '/' << b << '=' << d;
			}
			else if (a < 0) {
				cout << "(" << a << ")" << "/" << b << "=" << d;
			}
			else {
				cout << a << "/" << "(" << b << ")=" << d;
			}
			break;
		}


	}
}