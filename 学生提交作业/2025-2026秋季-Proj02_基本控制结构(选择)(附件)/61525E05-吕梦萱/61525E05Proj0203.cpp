//简单计算器进行整数运算
#include <iostream> 
#include<functional>
using namespace std;
#include<cmath>

//定义加减乘除
int add(int a, int b) { return a + b; }
int subtract(int a, int b) { return a - b; }
int multiply(int a, int b) { return a * b; }
int divide(int a, int b) { if (b!=0) return a / b; }

int main() {
	//将输入的运算符号转换为后续操作
	int(*operation)(int, int) = add;
	string f = "+";
	int a = 0, b = 0, c = 0;
	cin >> a >> f >> b;
	if (f == "+") {
		operation = add;
	}else if (f == "-") {
		operation = subtract;
	}else if (f == "*") {
		operation = multiply;
	}else if (b!=0 and f == "/") {
		operation = divide;
	}
	c = operation(a, b);//进行计算
	if (b == 0 and f == "/") {
		cout << "除数不能为0！";
	}
	else if (a < 0 and b < 0 and c < 0) {
		cout << "(" << a << ")" << f << "(" << b << ")" << "=" << "(" << c << ")";
	}
	else if (a < 0 and b < 0) {
		cout << "(" << a << ")" << f << "(" << b << ") " << "=" << c;
	}
	else if (a < 0 and c < 0) {
		cout << "(" << a << ")" << f << b << "=" << "(" << c << ")";
	}
	else if (b < 0 and c < 0) {
		cout << a << f << "(" << b << ")" << "=" << "(" << c << ")";
	}
	else if (a < 0) {
		cout << "(" << a << ")" << f << b << "=" << c;
	}
	else if (b < 0) {
		cout << a << f << "(" << b << ")" << "=" << c;
	}
	else if (c < 0) {
		cout << a << f << b << "=" << "(" << c << ")";
	}
	else cout << a << f << b << "=" << c;
}