//根据 Jacobi 迭代的基本原理，编程求解二元一次方程组的根
#include<iostream>
#include<cmath>
using namespace std;
void jacobi(double a11, double a12, double b1, double a21, double a22, double b2, double& x1_out, double& x2_out);
int main() {
	cout << "请输入二元一次方程组的系数：";
	double a11 = 0, a12 = 0, b1 = 0, a21 = 0, a22 = 0, b2 = 0;
	cin >> a11 >> a12 >> b1 >> a21 >> a22 >> b2;
	double x1 = 0, x2 = 0;
	jacobi( a11,  a12,  b1,  a21,  a22,  b2,x1,x2);
	cout << x1 << " " << x2;                               //利用传参的方法导出函数中解出来的根，方便后续的使用
	return 0;
}
void jacobi(double a11, double a12, double b1, double a21, double a22, double b2,double &x1_out,double &x2_out) {
	int ceiling = 100000, count = 0;
	if (a11 == 0 || a22 == 0) {                                    //检查分母为零的情况，体现了程序的健壮性
		cout << "错误" << endl;
		return;
	}
	static double x1_result = 0, x2_result = 0;
	double x1_now = 0, x2_now = 0;
	double x1_last = 0, x2_last = 0;
	double eps = 1e-6;
	double error = 0;
	do {
		count++;
		x1_now = (b1 - a11 * x1_last - a12 * x2_last + a11 * x1_last) / a11;
		x2_now = (b2 - a21 * x1_last - a22 * x2_last + a22 * x2_last) / a22;
		error = fabs(x1_now - x1_last);
		if (fabs(x1_now - x1_last) < fabs(x2_now - x2_last)) {
			error = fabs(x2_now - x2_last);
		}
		x1_last = x1_now;
		x2_last = x2_now;
	} while (error >= eps&&count<ceiling);                       //限制迭代的次数，体现健壮性
	cout << "x1:" << x1_now << "  " << "x2:" << x2_now << endl;
	x1_out = x1_now;
	x2_out = x2_now;
}
