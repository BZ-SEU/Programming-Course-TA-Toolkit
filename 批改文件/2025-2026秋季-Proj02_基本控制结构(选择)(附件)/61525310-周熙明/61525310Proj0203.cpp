#include<iostream>
using namespace std;
int main() {
	double a, c, d;
	char b;
	cin >> a >> b >> c;
	if (b == '/' && c == 0)
		cout << "除数不得为零";
	else {
		switch (b) {
		case '+':
			d = a + c; break;
		case '-':
			d = a - c; break;
		case '*':
			d = a * c; break;
		case '/':
			d = a / c; break;
		}
		cout << a << b << c << "=" << d;		//? 负数输出格式错
	}
}