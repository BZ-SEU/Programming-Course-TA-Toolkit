#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

double f(double x)
{
	double m = 1.0 / x;
	return m;
}

int integral_trapez(double a, double b, double eps, double& result)
{
	double h = b - a,_result = 0;
	for (int n = 1; ; n *= 2)
	{
		h = (b - a) / n;
		double _a = a,sum=0;
		for (int k = 1; k <= n; k++)
		{
			double _b = _a + h;
			sum += (f(_a) + f(_b)) * h / 2.0;
			_a = _b;
		}
		result = sum;
		if (fabs(result - _result) < eps)
			return n;
		else
			_result = result;
	}
}

int main()
{
	double a = 1, b[7] = { 3,0,10.65,0.25,10000,1,-1 }, eps = 1e-3,result=0;
	for (int num = 0; num <= 6; num++)
	{
		if (a <= 0 || b[num] <= 0)
			cout << "[1," << setw(8) << b[num] << "]        积分值：  无解" << endl;
		else if (a <=b[num])
			cout << "[1," << setw(8) << b[num] << "]        积分值：" << setw(8)<< result << setw(8) << "分割数:" << integral_trapez(a, b[num], eps, result) << endl;
		else
			cout << "[1," << setw(8) << b[num] << "]        积分值：" << setw(8) << -result << setw(8) << "分割数:" << integral_trapez(a, b[num], eps, result) << endl;
	}
}

/*
a）允许函数修改外部变量
b）n指数增长，更快得到近似值
*/