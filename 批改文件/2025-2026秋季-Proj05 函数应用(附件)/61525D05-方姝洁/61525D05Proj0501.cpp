#include<iostream>
#include<cmath>
using namespace std;
double epsilon{ 1e-6 };

void Jacobi(double a11, double a12, double b1, double a21, double a22, double b2) {
	double error{ 0 }, x1{ 0 }, x2{ 0 };
	double x1_, x2_;
	int n{ 1000 }, i{ 0 };

	do {
		x1_ = (b1 - a12 * x2) / a11;
		x2_ = (b2 - a21 * x1) / a22;

		error = max(fabs(x1_ - x1_), fabs(x2_ - x2));
		x1 = x1_; x2 = x2_;
		i += 1;

		if (i > n) {
			cout << "错误！" << endl;
			return;
		}
	} while (error > epsilon);

	cout << "x1=" << x1 << "  x2=" << x2;
}

int main() {
	double a11, a12, b1, a21, a22, b2;
	cout << "请输入系数：";
	cin >> a11 >> a12 >> b1 >> a21 >> a22 >> b2;
	Jacobi(a11, a12, b1, a21, a22, b2);
}

//可以吧void类型的函数改为有返回值的函数
//我限定了迭代次数，防止无解的方程循环过多次导致崩溃