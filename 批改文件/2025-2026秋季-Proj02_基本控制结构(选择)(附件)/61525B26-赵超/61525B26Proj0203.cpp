//简易计算器
#include <iostream>
using namespace std;

int main()
{
	int a, b, result; char opr;
	cout << "输入算式:";
	cin >> a >> opr >> b;
	if (opr == 43)		//? 用字符表示，代码可读性更好
	{
		result = a + b;
		if (b >= 0)
		cout << a << "+" << b << "=" << result << endl;
		else
		cout << a << "+(" << b << ")=" << result << endl;
	}
	else if (opr == 45)
	{
		result = a - b;
		if (b >= 0)
			cout << a << "-" << b << "=" << result << endl;
		else
			cout << a << "-(" << b << ")=" << result << endl;
	}
	else if (opr == 42)
	{
		result = a * b;
		if (b >= 0&&a>=0)
			cout << a << "*" << b << "=" << result << endl;
		else if(a>=0&&b<0)
			cout << a << "*(" << b << ")=" << result << endl;
		else if (b >= 0 && a < 0)
			cout <<"(" << a << ")*" << b << "=" << result << endl;
		else
			cout <<"(" << a << ")*(" << b << ")=" << result << endl;
	}
	else
	{
		if (b == 0)
				cout << "除数不能为零！！！！！！！！！！！！！！" << endl;
		else if (b > 0 && a >= 0) {
			result = a / b;
			cout << a << "/" << b << "=" << result << endl;
		}
		else if (a >= 0 && b < 0) {
			result = a / b;
			cout << a << "/(" << b << ")=" << result << endl;
		}
		else if (b > 0 && a < 0) {
			result = a / b;
			cout << "(" << a << ")/" << b << "=" << result << endl;
		}
		else {
			result = a / b;
			cout << "(" << a << ")/(" << b << ")=" << result << endl;
		}
	}
}