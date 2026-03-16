#include <iostream>
#include <iomanip>
using namespace std;

double high(double h, double r, int i)
{
	int num=0;
	double s = h;//s是总路程
	while (num < i)
	{
		++num;
		h = h * r;
		cout << setw(20) << num << setw(20) << s << setw(20) << h << endl;
		s = s + 2 * h;
	}
	return 0;
}

int main()
{
	double h, r;
	int i;
	cout << "input 初始高度，反弹率，反弹次数:";
	cin >> h >> r >> i;
	cout <<setw(20)<< "次数" << setw(20) << "总路程" << setw(20) << "反弹高度" << endl;
	high(h, r, i);
}

/*
递推算法，通过不断迭代让s叠加，h减小。
我认为递推更好，易于编写，次数更少。
*/