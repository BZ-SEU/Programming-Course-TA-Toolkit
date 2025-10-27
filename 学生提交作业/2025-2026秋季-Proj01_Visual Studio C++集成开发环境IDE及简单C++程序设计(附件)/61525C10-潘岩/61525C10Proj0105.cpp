#include<iostream>
using namespace std;
int main()
{
	int a;
	double s = 0;
	cout << "请输入五门成绩:";
	for (int i = 0; i < 5; i++)
	{
		cin >> a;
		s += a;
	}
	double ans;
	ans = s / 5.0;
	cout << "平均分为:" << ans << endl;
	return 0;
}