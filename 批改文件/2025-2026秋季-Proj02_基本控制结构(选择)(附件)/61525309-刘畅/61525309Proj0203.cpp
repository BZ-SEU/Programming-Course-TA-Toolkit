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
		c = a * b;		//? 少break； 
	default:			//？ 非法运算符不应运算，
		c = a / b;		//?  若b==0 ？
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
	



	


	


	
