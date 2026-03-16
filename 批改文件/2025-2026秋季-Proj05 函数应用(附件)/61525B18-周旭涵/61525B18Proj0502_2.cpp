#include<iostream>
using namespace std;
double high(double h, double r, int i)
{
	double H;
	if (i == 1)
	{
		return h * r;
	}
	else if (i > 1)
	{
		H = high(h, r, i - 1)*r;
	}   
}

int main()
{
	double h, H;
	double H_ = 0;
	double r;
	int i;
	double sum;
	cout << "请输入初始下落高度h，反弹率r，反弹次数i" << endl;
	cin >> h >> r >> i;
	sum = h;
	cout << "次数" << '\t' << "总路程" << '\t' << "反弹高度" << endl;
	for (int j = 1; j <= i; j++)
	{
		H = high(h, r, j);
		sum = sum + 2 * H_;
		H_ = H;
		cout << j << '\t' << sum << '\t' << H << endl;
	}



	system("pause");
	return 0;
}

//设计思想：当反弹次数为1时，反弹高度就是下落高度*r;当反弹次数大于1时，其第i次下落高度是第i-1次的反弹高度。

//递推算法更好。递推不会导致栈溢出，而且运行效率高于递归因为不用多次调用函数。