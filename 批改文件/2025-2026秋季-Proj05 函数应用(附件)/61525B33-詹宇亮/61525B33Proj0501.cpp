#include <iostream>
#include <cmath>
using namespace std;

//函数声明：Jacobi 迭代法求解二元一次方程组
void Jacobi(double a11, double a12, double b1, double a21, double a22, double b2);

int main() {
	double a11, a12, b1, a21, a22, b2;
	//从键盘输入方程组的参数
	cout << "请输入方程组的参数 (a11，a12，b1，a21，a22，b2): ";
	cin >> a11 >> a12 >> b1 >> a21 >> a22 >> b2;

	//调用自定义函数 Jacobi 求解
	Jacobi(a11, a12, b1, a21, a22, b2);
	return 0;
}

//自定义函数：使用 Jacobi 迭代法求解二元一次方程组
void Jacobi(double a11, double a12, double b1, double a21, double a22, double b2) {
	//设定精度要求
	const double epsilon = 1e-6;

	//初始化变量：x1 和 x2 的当前值和上一轮值
	double x1 = 0.0, x2 = 0.0; // 初始值
	double x1_new, x2_new;

	//迭代次数计数器（防止无限循环）
	int iter = 0;
	const int max_iter = 100000;

	//主迭代循环
	do {
		//Jacobi 迭代公式：
		x1_new = (b1 - a12 * x2) / a11;
		x2_new = (b2 - a21 * x1) / a22;

		//计算本次迭代误差
		double error = max(abs(x1_new - x1), abs(x2_new - x2));

		//更新循环体
		x1 = x1_new;
		x2 = x2_new;

		//控制迭代次数，防止死循环
		iter++;
		if (iter >= max_iter) {
			cout << "达到最大迭代次数，可能不收敛！" << endl;
			break;
		}

	} while (abs(x1_new - x1) >= epsilon || abs(x2_new - x2) >= epsilon);

	//输出结果（保留两位小数）
	cout << "x1 = " << fixed;
	cout.precision(2);
	cout << x1_new << "  x2 = " << x2_new << endl;
}