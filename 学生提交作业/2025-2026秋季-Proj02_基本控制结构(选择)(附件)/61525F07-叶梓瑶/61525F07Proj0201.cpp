//比较三个整数的相等情况
#include<iostream>
using namespace std;
int main()
{
	int num_1, num_2, num_3 ;
	cout << "请输入三个整数：";
	cin >> num_1 >> num_2 >> num_3;
	if (num_1 == num_2)
	{
		if (num_2 == num_3)
			cout << "三个数相等";
		else
			cout << "num_1 和 num_2 相等 ";
	}
	else
	{
		if (num_2 == num_3)
			cout << "num_2 和 num_3 相等";
		else
			cout << "三个数不相等 ";
	}
	return 0;
}