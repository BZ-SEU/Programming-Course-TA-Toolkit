#include<iostream>

using namespace std;
void Jacobi(double a11, double a12, double b1, double a21, double a22, double b2) {
	const double eps = 1e-6;
	double x1 = 0, x2 = 0;
	double c, d;
	do{
		c = x1;
		d = x2;
		x1 = (1 / a11) * (b1 - a11 * x1 - a12 * x2 + a11 * x1);
		x2 = (1 / a22) * (b2 - a21 * c - a22 * d + a22 * x2);
	} while (fabs(x1 - c) > eps || fabs(x2 - d) > eps);
	cout << "x1=" << x1 << ",  x2=" << x2 << endl;
}
int main() {
	cout << "请输入六个方程系数：a11,a12,b1,a21,a22,b2:" << endl;
	double a11, a12, b1, a21, a22, b2;
	cin >> a11 >> a12 >> b1 >> a21 >> a22 >> b2;
	if (a11 * a22 - a12 * a21 == 0) {
		cout << "无效，请重新输入" << endl;
	}
	else {
		Jacobi(a11, a12, b1, a21, a22, b2);
	}
	return 0;
}
//(a)
//(b)通过if防止出现无解或不定方程的情况；