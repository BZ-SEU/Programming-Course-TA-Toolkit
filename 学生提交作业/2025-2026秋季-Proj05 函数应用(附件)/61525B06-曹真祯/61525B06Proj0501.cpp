#include<iostream>
#include<cmath>
#include<iomanip>

using namespace std;

void Jacobi(double a11, double a12, double b1, double a21, double a22, double b2) {
	const double eps = 1e-6;          //迭代误差
	double x1 = 0, x2 = 0;            //初始迭代值
	double x1_ = 0, x2_ = 0;
	double error = INT_MAX;
	int count = 0;

	while (error >= eps) {
		x1_ = (b1 - a12 * x2) / a11;       //迭代公式
		x2_ = (b2 - a21 * x1) / a22;

		double error1 = fabs(x1_ - x1);          //误差计算
		double error2 = fabs(x2_ - x2);
		error = (error1 >= error2 ? error1 : error2);

		x1 = x1_;         //更新迭代值
		x2 = x2_;
		count++;

		if (count > 1e3) {             //防止无限循环
			cout << "迭代不收敛" << endl;
			return;
		}
	}
	cout << setprecision(3);         //输出结果
	cout << "x1=" << x1 << setw(5) << "x2=" << x2 << endl;
	return;
}

    /* 
	a)引用参数 &，让外部变量来接收解的值
	b)已防止了迭代不收敛造成的无限循环；还可以增加检查输入有效性、输出求解状态信息等
    */

int main() {
	double a11 = 0, a12 = 0, b1 = 0, a21 = 0, a22 = 0, b2 = 0;
	
	cout << "请输入方程组的系数(a11 a12 b1 a21 a22 b2)：";
	cin >> a11 >> a12 >> b1 >> a21 >> a22 >> b2;

	Jacobi(a11, a12, b1, a21, a22, b2);

	return 0;
}