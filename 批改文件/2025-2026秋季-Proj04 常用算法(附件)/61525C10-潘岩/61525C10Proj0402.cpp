#include<iostream>
using namespace std;
const double eps = 1e-6;
double a, b, c, d;
double cal(double m)
{
	return a * m * m * m + b * m * m + c * m + d;
}
double search(int a, int b) //二分搜零点
{
	double s = a, t = b;
	double mid = (s + t) / 2;
	while (fabs(cal(mid)) >= eps)
	{
		if (cal(mid) * cal(a) < 0) t = mid;
		if (cal(mid) * cal(b) < 0) s = mid;
		mid = (s + t) / 2;
	}
	return mid;
}
int main()
{
	int f = 0;
	double ans[3];//记录三个根
	cout << "请输入系数：";
	cin >> a >> b >> c >> d;
	if (cal(10) == 0) ans[f++] = 10;//判断末尾的10		//？ 按题意，应最后处理
	for (int i = -10; i <= 9; i++) //从-10到10搜索区间
	{
		if (cal(i) == 0) ans[f++] = i; //单独判断端点
		else if (cal(i) * cal(i + 1) < 0) ans[f++]=search(i, i + 1);//在开区间内搜索
	}
	for (int i = 0; i < f; i++)
	{
		cout << ans[i] << " ";
	}
	return 0;
}