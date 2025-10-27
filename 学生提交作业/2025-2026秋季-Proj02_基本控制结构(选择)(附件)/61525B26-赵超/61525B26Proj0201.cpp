//判断三个数相等情况
#include <iostream>
using namespace std;

int main()
{
	float a, b, c;
	cout << "输入三个数；" << endl;
	cin >> a >> b >> c;
	if ((a == b) && (a == c))
		cout << "都相等" << endl;
	else if (a == b)
		cout << "1,2相等" << endl;
	else if (c == b)
		cout << "2,3相等" << endl;
	else if (a == c)
		cout << "1,3相等" << endl;
	else
		cout << "都不相等" << endl;

}