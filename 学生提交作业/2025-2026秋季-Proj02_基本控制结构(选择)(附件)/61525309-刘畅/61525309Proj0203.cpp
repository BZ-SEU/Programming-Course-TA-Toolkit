#include<iostream>
using namespace std;
int main() {
	int a=0,b=0,c=0;
	char d;
	cout << "请输入整数运算式:" << endl;
	cin >> a >> d >> b;
	switch (d)
	{
	case'+':
		c = a + b;
		break;
	case'-':
		c = a - b;
		break;
	case'*':
		c = a * b;
	default:
		c = a / b;
		break;
	}
	if (a < 0 && b >= 0 && c >= 0)
	{
		cout << '(' << a << ')' << d << b << '=' << c << endl;
	}
	else if (a >= 0 && b < 0)
	{
		cout << a << d << '(' << b << ')' << '=' << c << endl;
	}
	else if (a >= 0 && b >= 0 && c< 0)
	{
		cout <<  a <<  d << b << '=(' << c <<')'<< endl;
	}
	else if(a<0&&b<0&&c>=0)
	{
		cout << '(' << a << ')' << d <<'(' <<b << ')=' << c << endl;
	}
	else if(a<0&&b>=0&&c<0)
	{
		cout << '(' << a << ')' << d << b << '=(' << c <<')'<< endl;
	}
	else if(a>=0&&b<0&&c<0)
	{
		cout << a << d << '(' << b << ')' << '=(' << c <<')'<< endl;
	}
	else if(a<0&&b<0&&c<0)
	{
		cout <<'('<< a<<')' << d << '(' << b << ')' << '=(' << c <<')'<< endl;
	}
	else
	{
		cout <<  a << d << b << '=' << c << endl;
	}
	return 0;
	
}
	



	


	


	
