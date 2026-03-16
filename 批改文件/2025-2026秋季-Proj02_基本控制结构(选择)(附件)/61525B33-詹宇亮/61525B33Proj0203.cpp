//编写整数四则运算简单计算器
#include<iostream>
using namespace std;
int main()
{
	cout << "请输入运算表达式:";
	int num1, num2, result=0;
	char option;
	//对运算操作进行讨论
	cin >> num1 >> option >> num2;
	switch (option)
	{
	case '+':
		result = num1 + num2;
		break;
	case '-':
		result = num1 - num2;
		break;
	case '*':
		result = num1 * num2;
		break;
	case '/':
		switch (num2)		//？此处采用if结构更好
		{
		case 0:
			cout << "除数不能为0!";
			return 1;
			break;
		default:
			result = num1 / num2;
		}
	}
	
	cout << (num1 < 0 ? "(" : "") << num1 << (num1 < 0 ? ")" : "")
		<< option
		<< (num2 < 0 ? "(" : "") << num2 << (num2 < 0 ? ")" : "")
		<< "="
		<< (result < 0 ? "(" : "") << result << (result < 0 ? ")" : "")
		<< endl;
	return 0;
}