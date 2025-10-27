#include "iostream"
using namespace std;

int main()
{
	//定义两个整数
	int x, y;
	cout << "Input x,y:";
	//从键盘键入两个整数
	cin >> x >> y;
	if (x > y)
	{
		cout << "The second integer is smaller, with a value of " << y << endl;
	}
	else
	{
		cout << "The first integer is smaller, with a value of " << x << endl;
	}
	return 0;
}
