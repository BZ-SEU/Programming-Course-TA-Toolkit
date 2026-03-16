//根据Jacobi迭代原理，自定义Jocobi函数求二元一次方程组的根
#include<iostream>
#include<cmath>
using namespace std;
void Jacobi(double a11, double a12, double b1, double a21, double a22, double b2);
int main()
{
	double a11, a12, a21, a22, b1, b2;
	cout << "请输入二元一次方程组的系数：" << endl;
	cin >> a11 >> a12 >> b1;
	cin >> a21 >> a22 >> b2;
	//检查首项，不能为0
	if (!a11||!a21)
	{
		cout << "错误！首项系数不为0！" << endl;
		return 0;
	}
	//检查迭代是否收敛
	if (fabs(a11)<= fabs(a12)|| fabs(a22) <= fabs(a21))
	{
		cout << "Jacobi迭代可能不收敛！" << endl;
		return 0;
	}
	cout << "解得：" << endl;
	Jacobi(a11, a12, b1, a21, a22, b2);
	return 0;
}
void Jacobi(double a11, double a12, double b1, double a21, double a22, double b2)
{
	double x1 = 0, x2 = 0;
	double sec_x1, sec_x2, error1, error2;
	do
	{
		sec_x1 = (b1 - a12 * x2) / a11;
		sec_x2 = (b2 - a21 * x1) / a22;
		error1 = fabs(sec_x1 - x1);
		error2 = fabs(sec_x2 - x2);
		x1 = sec_x1;
		x2 = sec_x2;
	} while (error1 >= 1e-6 || error2 >= 1e-6);
	cout << "x1=" << x1;
	cout << '\t' << "x2=" << x2 << endl;
}
/*
1.使用“引用”，修改原函数参数
void Jacobi(double a11, double a12, double b1, double a21, double a22, double b2 ,double &x1,double &x2);
2.健壮性：L12-17，检查首项不为0
  通用性：L18-23，检查迭代是否收敛
*/