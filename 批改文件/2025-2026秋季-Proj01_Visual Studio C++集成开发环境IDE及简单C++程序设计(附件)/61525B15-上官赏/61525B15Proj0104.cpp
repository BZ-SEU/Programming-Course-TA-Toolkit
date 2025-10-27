#include <iostream> 
using namespace std;

int main()
{
	int x, y = 114514;//这里y不赋值会报错  ？不会啊
	cout << "Input x,y:";
	// cin >> x, y; //这里不能用逗号,会把y当成常量，导致y的值不变
	cin >> x >> y; //正确写法
	if (x > y)
		cout << "The second integer is smaller, with a value of " << y << endl;
	else
		cout << "The first interger is smaller, with a value of " << x << endl;
	return 0;
}