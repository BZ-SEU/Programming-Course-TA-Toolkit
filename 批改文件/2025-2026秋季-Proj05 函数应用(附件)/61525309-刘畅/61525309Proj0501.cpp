#include<iostream>
#include<cmath>
using namespace std;
void Jacobi(double a11, double a12, double b1, double a21, double a22, double b2, double& x1, double& x2) {
	const double tolerance = 1e-6; // ？尽量不要用拼音命名变量吧
	double error1= 1,error2=1;
	x1 = 0;x2 = 0;
	for(int i=0;i<=1000;i++){
		double t1 = x1, t2 = x2;
		x1 = (1.0 / a11) * (b1 - a11 * x1 - a12 * x2 + a11 * x1);
		x2 = (1.0 / a22) * (b2 - a21 * x1 - a22 * x2 + a22 * x2);
		error1 = fabs(x1 - t1);
		error2 = fabs(x2 - t2);
		if (error1 < tolerance && error2 < tolerance)
			break;
	}
}
int main() {
	double a11, a12, b1, a21, a22, b2, x1, x2;
	cin >> a11 >> a12 >> b1 >> a21 >> a22 >> b2; // 对于输入格式没有说明，需要加个提示！！！
	Jacobi(a11, a12, b1, a21, a22, b2,x1,x2);
	cout << "x1="<<x1<<"  x2=" << x2;
	return 0;
}
/*
改进：可在Jacobi自定义为double型代码，如：
double Jacobi1(double a11, double a12, double b1, double a21, double a22, double b2, double& x1, double& x2) {
	const double yixiu = 1e-6;
	double error1 = 1, error2 = 1;
	x1 = 0;x2 = 0;
	for (int i = 0;i <= 1000;i++) {
		double t1 = x1, t2 = x2;
		x1 = (1.0 / a11) * (b1 - a11 * x1 - a12 * x2 + a11 * x1);
		x2 = (1.0 / a22) * (b2 - a21 * x1 - a22 * x2 + a22 * x2);
		error1 = fabs(x1 - t1);
		error2 = fabs(x2 - t2);
		if (error1 < yixiu && error2 < yixiu)
			break;
	}
	return x1;
}
double Jacobi2(double a11, double a12, double b1, double a21, double a22, double b2, double& x1, double& x2) {
	const double yixiu = 1e-6;
	double error1 = 1, error2 = 1;
	x1 = 0;x2 = 0;
	for (int i = 0;i <= 1000;i++) {
		double t1 = x1, t2 = x2;
		x1 = (1.0 / a11) * (b1 - a11 * x1 - a12 * x2 + a11 * x1);
		x2 = (1.0 / a22) * (b2 - a21 * x1 - a22 * x2 + a22 * x2);
		error1 = fabs(x1 - t1);
		error2 = fabs(x2 - t2);
		if (error1 < yixiu && error2 < yixiu)
			break;
	}
	return x2;
int main() {
	double a11, a12, b1, a21, a22, b2, x1, x2;
	cin >> a11 >> a12 >> b1 >> a21 >> a22 >> b2;
	cout<<Jacobi1(a11, a12, b1, a21, a22, b2, x1, x2)<<" "<<Jacobi2(double a11, double a12, double b1, double a21, double a22, double b2, double& x1, double& x2);
	return 0;
}
*/

