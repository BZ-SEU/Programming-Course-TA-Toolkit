#include<iostream>
#include<cmath>
#include<iomanip>
using namespace std;
double f(double x)
{
	return 1.0 / x;
}
double s(double x1,double x2)
{
	return (f(x1) + f(x2)) * fabs(x2 - x1) * 0.5;
}
int integral_trapez(double a, double b, double eps, double& result)
{
	int n = 1;//定义区间数
	double c = b - a;
	double t = 0;
	double sum = 0;
	for(n=1;;n*=2)
	{
		t=sum;
		sum = 0;
		for (int i = 0;i < n;i++) 
		{
			sum += s(a + 1.0*i / n * c, a + 1.0*(i + 1) / n * c);
		}
		if (fabs(sum - t) <= eps)
			break;
	}
	return n;
}
int main()
{
	double a = 1;
	double const eps = 1e-3;
	double b[7] = { 3, 0, 10.65, 0.25, 10000, 1, -1 };
	cout << "请输入一个集合（a，b）中的a:";
	cin >> a;
	for(int i=0;i<=6;i++)
	{
		if (a >= b[i]||(a*b[i]<=0))
			cout << "[" << a << "," << b[i]<<"]     积分值：无解" << endl;
		else
		{
			double result = 0;
			double h = fabs(a - b[i]);
			int d = integral_trapez(a, b[i], eps, result);
			for(int m=0;m<= d;m++)
			{
				result += s(a+(1.0 * m / (d + 1))*h, a+(1.0 * (m + 1) / (d+1))*h);
			}
			cout << "[" << a << "," << b[i] << "]    积分值：" << setw(5) << result << "       分割数：" << d << endl;
		}
	}
	return 0;
}
//引用传递比值传递更高效，便于在函数中修改result
//采用了什么方法提高效率？？