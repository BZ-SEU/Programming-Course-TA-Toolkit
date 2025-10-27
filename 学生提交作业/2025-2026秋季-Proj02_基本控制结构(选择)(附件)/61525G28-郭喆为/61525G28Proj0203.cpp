#include<iostream>
#include<cmath>
using namespace std;
int main() {
	int num1, num2;
	char op;
	cin >> num1 >> op >> num2;
	int result;
	bool A = true;
	switch (op) {
	case'+':
		result = num1 + num2;
		break;
	case'-':
		result = num1 - num2;
		break;
	case'*':
		result = num1 * num2;
		break;
	case'/':
		if (num2 == 0) {
			A = false;
		}
		else {
			result = num1 / num2;
		}break;
	default:
		A = false;
	}if (A)
	{
		if (num1 < 0) {
			cout << "(" << num1 << ") ";
		}
		else {
			cout << num1 << " ";
		} cout << op << " ";
		if (num2 < 0) {
			cout << "(" << num2 << ") ";
		}
		else {
			cout << num2 << " ";
		}if (result < 0) {
			cout << '=' << "(" << result << ")";
		}
		else { cout << '= ' << result; }
	}
	else {
		cout << "¸ñÊ½´íÎó";
	}
}
