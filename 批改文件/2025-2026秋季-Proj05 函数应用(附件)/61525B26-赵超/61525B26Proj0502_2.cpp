#include <iostream>
#include <iomanip>
using namespace std;

double high(double h, double r, int i)
{
	if (i == 0)
		return h;
	else
		return high(h, r, i - 1)*r;
}
int main()
{
	double h, r;
	int i;
	cout << "输入 初始高度，反弹率，反弹次数:";
	cin >> h >> r >> i;
	cout << setw(20) << "次数" << setw(20) << "总路程" << setw(20) << "反弹高度" << endl;
	double s = h;
	for (int n = 1; n <= i; n++)
	{
		cout << setw(20) << n << setw(20) << s << setw(20) << high(h,r,n) << endl;
		s = s + 2*high(h, r, n);
	}
}