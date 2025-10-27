#include<iostream>
#include <cmath>
using namespace std;
int main()
{
	double a = 0, b = 0,r=0;
	char op;
	cout << "请输入算式：";
	cin >> a >> op>>b;
	if (op == '/' && b == 0)
		cout << "除数不能为0" << endl;
	switch (op) {
	case'+':r = a + b; break;
	case'-':r = a - b; break;
	case'*':r = a * b; break;
	case'/':r = a / b; break;
	default:cout << op << "是无效运算符";
	}
	if (a < 0 && b>0&&r>0 )
		cout << "(" << a << ")" << op << b << "=" << r << endl;
	if (a < 0 && b >0&&r<0)
		cout << "(" << a << ")" << op << b  << "=" <<"(" << r<<")" << endl;
	if (b < 0 && a>0&&r> 0 )
		cout << a << op << "(" << b << ")" << "=" << r << endl;
	if (a > 0 && b < 0&&r<0)
		cout <<a  << op << "(" << b << ")" << "=" <<"("<< r<<")" << endl;
	if (a < 0 && b < 0 &&r>0)
		cout << "(" << a << ")" << op << "(" << b << ")" << "=" << r << endl;
	if (a < 0 && b < 0&&r<0)
		cout << "(" << a << ")" << op << "(" << b << ")" << "=" <<"("<< r<<")" << endl;
	return 0;
}