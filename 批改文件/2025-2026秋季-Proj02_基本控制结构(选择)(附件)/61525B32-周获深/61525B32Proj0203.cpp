#include <iostream>
#include <string>
using namespace std;

int main() {
	int num1, num2;
	char op;
	cin >> num1 >> op >> num2;  //？给出必要的提示信息
	int anss;
	bool fl = true;
	switch (op) {
	case '+':
		anss = num1 + num2;
		break;
	case '-':
		anss = num1 - num2;
		break;
	case '*':
		anss = num1 * num2;
		break;
	case '/':
		if (num2 == 0) {
			fl = false;
		}
		else {
			anss = num1 / num2;
		}
		break;
	default:
		fl = false;
		break;
	}
	if (fl) {
		if (num1 < 0)cout << "(" << num1 << ")";
		else cout << num1;

		cout << " " << op << " ";
		if (num2 < 0)cout << "(" << num2 << ")";
		else cout << num2;
		cout << " = ";
		if (anss < 0)cout << "(" << anss << ")" << endl;
		else cout << anss << endl;
	}
	else {
		if (op == '/' && num2 == 0) {
			cout << "除数不能为0！" << endl;
		}
		else {
			cout << "算个数都能给错式子，搞笑吗！" << endl;
		}
	}
	return 0;
}