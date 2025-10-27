// 实现简单的计算器
#include<iostream>
#include<sstream>
#include<string>
using namespace std;
int main() {
	int num1, num2;
	char x;
	cin >> num1 >> x >> num2;
	int result{};
	//判断输出的符号来选择计算方式
	if (x == '+') {
		result = num1 + num2;
	}
	if (x == '-') {
		result = num1 - num2;
	}
	if (x == '*') {
		result = num1 * num2;
	}
	if (x == '/') {
		if (num2 == 0) {
			cout << "除数不能为0" << endl;
		}
		else result = num1 / num2;
	}
	//将数字int转化为tring的字符串类型，方便给负数添加括号
	string c;
	if (num1 < 0) {
		ostringstream oss;
		oss << num1;
		c = oss.str();
		c = "(" + c + ")";
	}
	string e;
	if (num1 < 0) {
		ostringstream oss;
		oss << num1;
		e = oss.str();
		e = "(" + e + ")";
	}
	if (result < 0) {
		cout << c << x << e << "=(" << result << ")";
	}
	else cout << c << x << e << "=" << result << endl;
	return 0;
}