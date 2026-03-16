#include<iostream>
using namespace std;
int main()
{
	int a = 0, b = 0, c = 0;
	cout << "请输入三个数：";
	cin >> a >> b >> c;
	if (a == b && b == c) 
		cout << "三个数相等" << endl;
	else if (a == b || a == c || b == c) 
		cout << (a == b ? "第一个和第二个相等" : a == c ? "第一个和第三个相等" : b == c ? "第二个和第三个相等" : 0) << endl;
	else 
		cout << "三个数均不相等" << endl;
	return 0;
}