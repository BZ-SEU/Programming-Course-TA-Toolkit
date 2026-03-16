#include<iostream>
#include<cmath>
using namespace std;

void Jacobi(double a11, double a12, double b1, double a21, double a22, double b2)
{
	double x1=0, x2=0;
	for (int i = 1; 1; i++) {
		double x11 = x1, x22 = x2; 
		x1 = (1 / a11) * (b1 - a12 * x22);
		x2 = (1 / a22) * (b2 - a21 * x11);
		double d1 = fabs(x1 - x11), d2 = fabs(x2 - x22);
		double error = 1e-6;
		if (d1 < error && d2 < error) {
			cout << "x1=" << x11 << "   " << "x2=" << x22 << endl;
			break;
		}
	}
}
int main() {
	cout << "请依次输入二元一次方程组的数据:"<<endl;
	double a11, a12, b1, a21, a22, b2;
	cin >> a11 >> a12 >> b1 >> a21 >> a22 >> b2;
	Jacobi(a11, a12, b1, a21, a22, b2);
}
//a)可以把void改成return，让函数有参有返
//b)健壮性：加入有关a11和a22是否为0的判断，加入有关方程组是否有解以及解的个数是否恰好为2的判断