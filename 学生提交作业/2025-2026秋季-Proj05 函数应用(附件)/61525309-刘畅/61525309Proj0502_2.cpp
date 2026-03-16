#include<iostream>
#include<iomanip>
using namespace std;
double high(double h, double r, int i)
{
	if (i == 0)
	{
		return h;
	}
	return high(h, r, i - 1) * r;
}
int main()
{
	double h, r, i;
	cout << "请输入下落高度h，反弹率r，反弹次数i：";
	cin >> h >> r >> i;
	cout << "次数         总路程          反弹高度" << endl;
	double sum = h;
	for(int n=1;n<=i;n++)
	{
		cout << setw(4) << n << "        " << setw(7) << sum << "         " << setw (9)<< high(h, r, n) << endl;
		sum += (2 * high(h, r, n));
	}
	return 0;
}
//我认为递推法更好，递归法需要反复调用函数，效率更低
