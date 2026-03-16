//对于问题a:将函数返回值改为pair<double,double>
#include<iostream>
#include<cmath>
#include<iomanip>
using namespace std;
const int n = 1000000;
const double sgma = 1e-6;
void Jacobi(double a11, double a12, double b1, double a21, double a22, double b2, double& x1, double& x2) {
	double x1_new, x2_new;
	int x0 = 0;
	if (fabs(a11) < sgma || fabs(a22) < sgma) {
		cout << "主对角线为零，无法进行迭代" << endl;//这里考虑了分母不能为零的问题
		return;
	}
	while (x0 < n) {
		x1_new = (b1 - a12 * x2) / a11;
		x2_new = (b2 - a21 * x1) / a22;
		if (fabs(x1 - x1_new) <= sgma && fabs(x2 - x2_new) <= sgma) {
			cout << fixed << setprecision(2);
			cout << "x1=" << x1_new << setw(5) << "x2=" << x2_new << endl;
			cout << "迭代次数=" << x0 << endl;
			return;
		}
		x1 = x1_new;
		x2 = x2_new;
		x0++;
	}
	cout << "达到最大次数仍未收敛,可能是方程无解导致" << endl;//考虑到假如是 1 2 4 2 4 5 这样本来就无解的方程组，防止死循环
}
int main() {
	double a11, a12, b1, a21, a22, b2, x1 = 0.0, x2 = 0.0;
	cout << "请输入方程的六个参数：";
	cin >> a11 >> a12 >> b1 >> a21 >> a22 >> b2;
	Jacobi(a11, a12, b1, a21, a22, b2, x1, x2);
	return 0;
}
//通用性思考：可以试着改成n元方程组的求解代码