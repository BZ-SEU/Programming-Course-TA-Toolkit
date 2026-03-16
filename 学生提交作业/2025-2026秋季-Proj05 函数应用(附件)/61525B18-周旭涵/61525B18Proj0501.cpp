#include<iostream>
#include<cmath>
#include<iomanip>
using namespace std;
double max(double a, double b)
{
	return a > b ? a : b;
}
void Jacobi(double a11, double a12, double b1, double a21, double a22, double b2)
{
	double x1=0, x2=0;
	double x1_ = 0, x2_ = 0;
	if (a11/a12==a21/a22&&a11/a12==b1/b2&&a21/a22==b1/b2)
	{
		cout << "方程组有无穷多解" << endl;
	}
	if (a11 / a12 == a21 / a22&&a11/a12!=b1/b2)
	{
		cout << "方程组无解" << endl;
	}
	else
	{
		do
		{
			x1 = x1_;
			x2 = x2_;
			x1_ = (b1 - a12 * x2) / a11;
			x2_ = (b2 - a21 * x1) / a22;
		} while (max(fabs(x1_ - x1), fabs(x2_ - x2)) >= 1e-6);
		cout << "x1=" << x1_ << setw(4) << "x2=" << x2_ << endl;
	}
}
int main()
{
	double a11, a12, b1, a21, a22, b2;
	cout << "请按序输入a11,a12,b1,a21,a22,b2" << endl;
	cin >> a11 >> a12 >> b1 >> a21 >> a22 >> b2;
	Jacobi(a11, a12, b1, a21, a22, b2);

	system("pause");
	return 0;
}
//函数改为
//double root1(double a11, double a12, double b1, double a21, double a22, double b2, double &root2)
//{
//	double x1 = 0, x2 = 0;
//	double x1_ = 0, x2_ = 0;
//	do
//	{
//		x1 = x1_;
//		x2 = x2_;
//		x1_ = (b1 - a12 * x2) / a11;
//		x2_ = (b2 - a21 * x1) / a22;
//	} while (max(fabs(x1_ - x1), fabs(x2_ - x2)) >= 1e-6);
//	root2 = x2_;
//	return x1_;
//}

//采用判断两方程的系数是否为倍数关系以及最后常数倍是否也相等来排除无解以及无穷多解的情况。提高代码的健壮性。