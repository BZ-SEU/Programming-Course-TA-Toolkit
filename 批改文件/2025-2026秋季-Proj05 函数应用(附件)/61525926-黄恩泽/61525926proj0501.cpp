#include <iostream>
#include <cmath> //包含fabs函数!
using namespace std;
double const1 = 0, const2 = 0;
void Jacobi(double a11, double a12, double b1, double a21, double a22, double b2);

int main() {
	double  a11, a12, b1, a21, a22, b2, m, n, p = 1e-6;
	cout << "按照 a11, a12, b1, a21, a22, b2 的顺序输入六个参数：" << endl;
	cin >> a11 >> a12 >> b1 >> a21 >> a22 >> b2;
	if (a11 != 0 and a12 != 0 and a21 != 0 and a22 != 0) {          //防止分母为零
		double t = 1;
		int count = 0;
		for (int i = 1; t > p; i++) {
			m = const1;
			n = const2;
			Jacobi(a11, a12, b1, a21, a22, b2);
			t = fabs(const1 - m);
			if (fabs(const2 - n) > fabs(const1 - m))
				t = fabs(const2 - n);
			count++;
			if (count > 1000000)
				break;              //防止无限循环
		}
		if (count > 1000000)
			cout << "方程有无数组解";           //防止两个方程参数各自成比例
		else
			cout << "x1=" << const1 << "    x2=" << const2 << endl;
	}
	else
		cout << "这不是两个二元一次方程" << endl; // ???

	return 0;
}

void Jacobi(double a11, double a12, double b1, double a21, double a22, double b2)         //最简单的办法是用全局变量表示两个为常数的迭代初值
{
	const1 = (b1 - a12 * const2) / a11;
	const2 = (b2 - a21 * const1) / a22;
}