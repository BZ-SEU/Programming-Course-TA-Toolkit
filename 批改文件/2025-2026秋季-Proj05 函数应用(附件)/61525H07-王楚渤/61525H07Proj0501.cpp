#include<iostream>
#include<cmath>
using namespace std;
void Jacobi(double a11, double a12, double b1, double a21, double a22, double b2, double& x1, double& x2) {
	double x1_, x2_;//此处我使用了引用，直接把结果给x1、x2，方便其后续的使用
	double error = 1;
	while (error > 1e-6) {
		x1_ = x1;
		x2_ = x2;
		x1 = (b1 - a12 * x2_) / a11;
		x2 = (b2 - a21 * x1_) / a22;
		error = fabs(x1 - x1_) <= fabs(x2 - x2_) ? fabs(x2 - x2_) : fabs(x1 - x1_);//用三目运算符代替if，简化计算
	}
}
int main() {
	double a11, a12, b1, a21, a22, b2;
	cout << "请输入参数" << endl;
	cin >> a11 >> a12 >> b1 >> a21 >> a22 >> b2;
	double x1=0, x2=0;
	Jacobi(a11, a12, b1, a21, a22, b2, x1,x2);
	cout <<"x1="<< x1 << endl <<"x2=" << x2;
}