#include<iostream>
using namespace std;
int main()
{
	int x,y; //定义两个整数 
	cout << "Input x,y:" << endl;
	cin>>x>>y; //从键盘键入两个整数 
	if (x > y)
		cout << "The second integer is smaller, with a value of " << y << endl;
	else
		cout << "The first integer is smaller, with a value of " << x << endl;

	system("pause");
    return 0;
} // 注释写的不错