#include<iostream>
using namespace std;

int main() {
	int a, b, result = 0;  //被除数为a 除数为b
	char op; //op为运算符号
	cout << "请输入两个整数的整数算术运算表达式：" << endl;
	cin >> a >> op >> b;
	switch (op) {     //用switch case结构进行计算
	case '+':
		result = (a + b);
		break;
	case '-':
		result = (a - b);
		break;
	case '*':
		result = (a * b);
		break;
	case '/':
		if (b == 0) {
			result = 0;   //防止运行报错
		}
		if (b != 0) {
			result = (a / b);
		}
		break;
	}
	if (b == 0 && op == '/')
		cout << "除数不能为0！" << endl;
	else {
		if (a >= 0 && b >= 0)
			cout << a << op << b << "=" << result;
		if (a >= 0 && b < 0)
			cout << a << op << "(" << b << ")" << "=" << result;
		if (a < 0 && b >= 0)
			cout << "(" << a << ")" << op << b << "=" << result;
		//为负数输出增添括号
	}
}
