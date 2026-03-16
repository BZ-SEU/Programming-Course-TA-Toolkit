#include<iostream>
#include<string>
using namespace std;

string formatNumber(int num) {
	if (num < 0) {
		return "(" + to_string(num) + ")";
	}
		return to_string(num);
}
int main() {
	cout << "请输入两个数字进行运算" << endl;
	int num1, num2;
	char op;
	cin >> num1 >> op >> num2;
	int result;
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
			cout << "除数不能为0" << endl;
			return 0;
		}
		else {
			result = num1 / num2;
		}
	}
	cout << formatNumber(num1)<<op<<formatNumber(num2)<<"="<<formatNumber(result);
	return 0;
}