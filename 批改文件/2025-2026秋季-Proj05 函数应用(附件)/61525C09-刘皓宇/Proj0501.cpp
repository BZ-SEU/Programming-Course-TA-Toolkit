#include<iostream>
#include<cmath>
#include<iomanip>
using namespace std;
void Jacobi(double a11, double a12, double b1, double a21, double a22, double b2);
int main() {
	double a11, a12, b1, a21, a22, b2;
	cout << "请输入参数" << endl;
	cin >> a11 >> a12 >> b1 >> a21 >> a22 >> b2;
	Jacobi(a11, a12, b1, a21, a22, b2);
	return 0;
}
void Jacobi(double a11, double a12, double b1, double a21, double a22, double b2) {
	const double epsilon = 1e-6;//迭代误差
	double x1 = 0.0, x2 = 0.0;//初值
	double next_x1, next_x2, error;
	int MAX_ITERATIONS = 10000;//设置最大迭代次数，防止死循环。
	int iter = 0;//记录当前迭代次数。
	do {
		next_x1 = (b1 - a12 * x2) / a11;
		next_x2 = (b2 - a21 * x1) / a22;//利用Jacobi迭代公式
		error = max(fabs(next_x1 - x1), fabs(next_x2 - x2));//计算误差
		x1 = next_x1;
		x2 = next_x2;//更新迭代值
		iter++;
		if (iter > MAX_ITERATIONS) {//防止死循环
			cout << "无解" << endl;
			return;
		}
	} while (error > epsilon);
	cout << fixed << setprecision(2);
	cout << "x1=" << x1 << "x2=" << x2 << endl;
}
/*改进方案：修改函数返回类型，使其返回解的数组
提高代码性能:
通用性：算法思想可以推广到n元线性方程组*/
