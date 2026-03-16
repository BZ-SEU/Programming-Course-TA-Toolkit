//用jacobi迭代求二元一次方程组的根
#include<iostream>
using namespace std;
#include<cmath>

//自定义函数jacobi
void jacobi(double a11, double a12, double b1, double a21, double a22, double b2) {
	double x1 = 0, x2 = 0;
	double x1new, x2new;
	x1new = (b1 - a12 * x2) / a11;
	x2new = (b2 - a21 * x1) / a22;
	double error1 = 1, error2 = 1;
	int max = 1000, n = 0;
	while (error1 > 1e-6 || error2 > 1e-6&&n<=1000) {
		x1 = x1new;
		x2 = x2new;
		x1new = (b1 - a12 * x2) / a11;
		x2new = (b2 - a21 * x1) / a22;
		error1 = fabs(x1new - x1), error2 = fabs(x2new - x2);
		n++;
	}
	cout << "x1=" << x1new << "\tx2=" << x2new;
}

//输入系数，调用jacobi函数求解并输出
int main() {
	double a11, a12, b1, a21, a22, b2;
	cout << "请依次输入方程组的系数：" << endl;
	cin >> a11 >> a12 >> b1 >> a21 >> a22 >> b2;
	jacobi(a11, a12, b1, a21, a22, b2);

}
//4.（1）可以在jacobi函数中加引用参数double&x1和double&x2来返回结果
//（2）限制最大迭代次数防止无限循环。