#include <iostream>
using namespace std;

/*
编写C++程序，实现简单计算器：对键盘输入的包含有 +、-、*、/ 四种算术运算符的整数算术运算表达式（不考虑有括号输入情况），给出算式的计算结果。
【要求】
1） 能处理除数为0的情况；
2） 案例：
若键盘输入：4 + 15，程序输出结果为： 4 + 15 = 19
若键盘输入：14 - -5，程序输出结果为： 14 - (-5) = 19
若键盘输入： -4 * 5，程序输出结果为： (-4)* 5 = (-20)
若键盘输入： 100 / 0，程序输出结果为： 除数不能为0！
若键盘输入： -50 / 3，程序输出结果为： (-50)/ 3 = (-16) 3）
【注】： i. 4 + 15 下划线表示由键盘键入。输入信息为： 4空格+空格15； ii. iii. 4. 可定义三个变量，分别存储从键盘键入的两个操作数，一个操作符； 负数输出增添括号。
*/

// 判断操作数的正负(写在if里代码重复量太大，故写在函数中)
void numOut(double num)
{
	if (num < 0)
		cout << "(" << num << ")";
	else
	{
		cout << num;
	}
}
int main() 
{
	// 通过键盘键入分别接收操作数1、操作符、操作数2
	int num1, num2;
	string method;
	cout << "请输入您的计算式： " << endl;
	cin >> num1 >> method >> num2;

	// 通过判断运算符决定并输出计算式 
	if (method == "+")
	{
		numOut(num1);
		cout << " + ";
		numOut(num2);
		cout << " = "; 
		numOut(num1 + num2);
	}
	else if (method == "-")
	{
		numOut(num1);
		cout << " - ";
		numOut(num2);
		cout << " = ";
		numOut(num1 - num2);
	}
	else if (method == "*")
	{
		numOut(num1);
		cout << " * ";
		numOut(num2);
		cout << " = ";
		numOut(num1 * num2);
	}
	else if (method == "/")
	{
		// 判断除数是否为0
		if (num2 == 0) {
			cout << "除数不能为0！" << endl;
			return 0;
		}
		numOut(num1);
		cout << " / ";
		numOut(num2);
		cout << " = ";
		numOut(num1 / num2);
	}
	else
	{
		cout << "您输入的计算式无法计算！" << endl;
	}

	return 0;
}