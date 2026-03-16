//比较三个整数的相等情况
#include <iostream>
using namespace std;
int main()
{
	int a, b, c;
	cout << "请依次输入三个整数:";
	cin >> a >> b >> c;
	if (a == b and b == c)//进行第一次判断
		cout << "三个整数均相等" << endl;
	else
	{
		if (a == b)
			cout << a << "=" << b << endl;		//? 注意：输出不是 a==b 形式
		else if (b == c)
			cout << b << "=" << c << endl;
		else if (a == c)
			cout << a << "=" << c << endl;//分别进行三次判断
		else
			cout << "三个整数均不相等" << endl;
	}
	return 0;
}