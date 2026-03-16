#include<iostream>
using namespace std;
double high(double h, double r, int i)
{
	double hi = h;
	for (int j = 1; j <= i; j++)
	{
		hi = hi * r;
	}
	return hi;
}

int main()
{
	double h,H;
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
		sum = sum+2*H_;
		H_ = H;
		cout << j << '\t' << sum << '\t' << H << endl;
	}


	system("pause");
	return 0;

}
//每一次反弹高度都是下一次的下落高度，递推得出第i次的反弹高度