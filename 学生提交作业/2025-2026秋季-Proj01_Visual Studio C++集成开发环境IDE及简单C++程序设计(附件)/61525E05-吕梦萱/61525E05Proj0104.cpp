//从键盘键入两个数，输出最小的数 
#include <iostream> 
using namespace std;

int main()
{
	int x,y;//定义两个整数 
	cout << "Input x,y:";
	cin >> x >> y; //从键盘键入两个整数 
	if (x > y)
		cout << "The second integer is smaller, with a value of" << y << endl;
	else
		cout << "The second integer is smaller, with a value of" << x << endl; //模仿上面代码，输出结果 
	return 0;
}