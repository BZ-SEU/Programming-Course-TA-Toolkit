#include <iostream>
#include <cmath>
#include <string>
bool approximatelyEqual(double a, double b, double epsilon = 0.1) {
	return std::fabs(a - b) < epsilon;
}
int main() {
	using namespace std;
	int a=0, b=0;
	int Result = 0;
	char Sign;
	cout << "input a and sign and b";
	cin >> a >> Sign >> b;
	if (Sign == '+') {
		Result = a + b;
	}
	else if (Sign == '-') {
		Result = a - b;
	}
	else if (Sign == '*') {
		Result = a * b;
	}
	else if (Sign == '/') {
		if (b == 0) {
			cout << "Divisor can't be 0.";
			return 0;
		}
		Result = (int)a / b;
	}
	else {
		cout << "unexpect sign.";
		return 0;
	}
	if (a < 0 && b < 0) {
		cout << "(" << a << ")"<<Sign<<"(" << b << ") = " << Result;
	}
	else if (a < 0) {
		cout << "(" << a << ")" << Sign  << b << "= " << Result;
	}
	else if (b < 0) {
		cout << a  << Sign << "(" << b << ") = " << Result;
	}
	else {
		cout << a << Sign << b << "= " << Result;

	}
	return 0;
}