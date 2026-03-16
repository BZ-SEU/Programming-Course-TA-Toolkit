#include <iostream>
#include <cmath>
using namespace std;

void jacobi(double a11, double a12, double b1, double a21, double a22, double b2)
{
	double x1 = 0, x2 = 0, eps = 1e-6, t1 = 0, t2 = 0, error = INT_MAX;
	while (error > eps)
	{
		t1 = x1;
		t2 = x2;
		x1 = 1.0 / a11 * (b1 - a11 * t1 - a12 * t2 + a11 * t1);
		x2 = 1.0 / a22 * (b2 - a21 * t1 - a22 * t2 + a22 * t2);
		if (fabs(x1 - t1) > fabs(x2 - t2))
			error = fabs(x1 - t1);
		else
			error = fabs(x2 - t2);
	}
	cout << "x1=" << x1 << " " << "x2=" << x2;
}

int main()
{
	double a11, a12, b1, a21, a22, b2;
	cout << "按顺序输入第一个式子的系数和第二个式子的系数：";
	cin >> a11 >> a12 >> b1 >> a21 >> a22 >> b2;
	jacobi(a11, a12, b1, a21, a22, b2);
}