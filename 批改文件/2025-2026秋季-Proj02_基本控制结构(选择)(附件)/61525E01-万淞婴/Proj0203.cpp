#include<iostream>
#include<string>
using namespace std;
string F(int num) {
	if (num < 0) {
		return "(" + to_string(num) + ")";
	}
	else {
		return  to_string(num);
	}
}
int main()
{
	cout << "输入一个算式:（四则运算，形式为a空格+空格b)  ";
	int num1, num2;
	char op;
	cin >> num1 >> op >> num2;
	if (op == '/' && num2 == 0 ) {
		
			cout << "除数不能为零！";
			
		}
	else {

			switch (op) {
			case'+':cout << F(num1) << op << F(num2) << "=" << num1 + num2 << endl; break;
			case'-':cout << F(num1) << op << F(num2) << "=" << num1 - num2 << endl; break;
			case'*':cout << F(num1) << op << F(num2) << "=" << num1 * num2 << endl; break;
			case'/':cout << F(num1) << op << F(num2) << "=" << num1 / num2 << endl; break;
			default:cout << op << "无效！";
			}
		}
	
	return 0;
}