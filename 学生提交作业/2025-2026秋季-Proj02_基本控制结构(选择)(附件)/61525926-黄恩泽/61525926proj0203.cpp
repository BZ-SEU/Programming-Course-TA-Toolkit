#include <iostream>
#include <string>
using namespace std;

int main() {
	int a, b;
	string t;
	cout << "请按：第一个数 空格 运算符号 空格 第二个数 的形式输入" << endl;
	cin >> a >> t >> b;
	if (t == "+") {
		cout << "原式=";
		if (a < 0)
			cout << "(" << a << ")";
		else
			cout << a;
		cout << t;
		if (b < 0)
			cout << "(" << b << ")";
		else
			cout << b;
		cout << "=" << (a + b) << endl;
	}
	else {
		if (t == "-") {
			cout << "原式=";
			if (a < 0)
				cout << "(" << a << ")";
			else
				cout << a;
			cout << t;
			if (b < 0)
				cout << "(" << b << ")";
			else
				cout << b;
			cout << "=" << (a - b) << endl;
		}
		else {
			if (t == "*") {
				cout << "原式=";
				if (a < 0)
					cout << "(" << a << ")";
				else
					cout << a;
				cout << t;
				if (b < 0)
					cout << "(" << b << ")";
				else
					cout << b;
				cout << "=" << (a * b) << endl;
			}
			else {
				if (t == "/") {
					if (b == 0)
						cout << "除数不能为零！";
					else {
						cout << "原式=";
						if (a < 0)
							cout << "(" << a << ")";
						else
							cout << a;
						cout << t;
						if (b < 0)
							cout << "(" << b << ")";
						else
							cout << b;
						cout << "=" << (a / b) << endl;
					}
				}
				else
					cout << "无效的运算符号";
			}
		}
	}
	return 0;
}