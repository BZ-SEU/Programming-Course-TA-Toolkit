#include<iostream>
using namespace std;
int main()
{
	
	int a, b,d;
	char c;
	cin >> a >> c >> b;
	if (c != '+' && c != '-' && c != '*' && c != '/')
	{
		cout << "运算符输入错误";
		return 0;
	}
	
	else
		if (c == '/' && b == 0)
		{
			cout << "除数不能为0！！！";
			return 0;
		}
		else
			if (c == '/' && b != 0)
				d = a / b;
			else
				if (c == '+')
					d = a + b;
				else
					if (c == '-')
						d = a - b;
					else
						if (c == '*')
							d = a * b;
	if (a < 0&&b < 0)
		cout << "(" << a << ")" << c << "(" << b << ")" << "=" << d;
	else
		if(a<0&&b>=0)
			cout << "(" << a << ")" << c << b << "=" << d;
		else
			if(a>=0&&b<0)
				cout << a << c << "(" << b << ")" << "=" << d;
			else
				cout << a << c << b << "=" << d;
	return 0;
}