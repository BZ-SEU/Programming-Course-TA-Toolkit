#include<iostream>
#include<string>
using namespace std;
string formatNumber(int num){
	if (num < 0)
		return"(" + to_string(num) + ")";
}
int main() {
	int num1, num2;
	char t;
	cout << "请输入算式：";
	cin >> num1 >> t >> num2;
	if (t == '/' && num2 == 0) {
		cout << "除数不能为0！" << endl;
		return 0;
	}
	int result;
	bool operation = true;
	switch (t) {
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
		result = num1 / num2;		//? 除数为0 ？
		break;
	default:
		operation = false;
		cout << "不支持该操作！" << endl;
		return 0;
	}
	cout << formatNumber(num1) << "  " << t << "  " << formatNumber(num2) << "=" << formatNumber(result) << endl;
	return 0;
}