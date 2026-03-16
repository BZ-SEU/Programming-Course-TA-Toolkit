#include <iostream>
#include <cmath>
using namespace std;

const double epsilon = 1e-6; // 迭代误差

void Jacobi(double a11, double a12, double b1, double a21, double a22, double b2); // 使用Jacobi迭代公式解二元一次方程组的函数

int main()
{
	double a11, a12, b1, a21, a22, b2;
	cout << "请输入二元一次方程组相应的系数：" << endl;
	cin >> a11 >> a12 >> b1 >> a21 >> a22 >> b2;
	Jacobi(a11, a12, b1, a21, a22, b2);
}

void Jacobi(double a11, double a12, double b1, double a21, double a22, double b2)
{
	// 首先判断传入的参数是否合法
	if (a11 == 0 || a22 == 0) // 分母不能为0
	{
		cout << "您输入的方程中a11或a22为0，无法使用Jacobi公式求解";
		return;
	}
	if (a11 * a22 - a12 * a21 == 0) // 系数矩阵不为0
	{
		cout << "您输入的方程不具有唯一解";
		return;
	}
	// 定义xi的迭代初始值为0，同时定义用于递推的xi的下一项
	double x1_k{ 0.0 }, x2_k{ 0.0 }, x1_k_1, x2_k_1;

	// 通过迭代公式计算，置于while循环中判断方程的根是否满足error < episilon
	/*
	Jacobi迭代公式在二元一次方程组中的形式为:
	(1)a11 x1 + a12 x2 = b1
	(2)a21 x1 + a22 x2 = b2
	-> x1_k_1 = 1.0 / a11 * (b1 - (a11 * x1_k + a12 * x2_k) + a11 * x1_k) = (b1 + a12 * x2_k) / a11
	   x2_k_1 = 1.0 / a22 * (b2 - (a21 * x1_k + a22 * x2_k) + a22 * x2_k) = (b2 - a21 * x1_k) / a22
	*/

	// 第一次迭代后所得的项
	x1_k_1 = (b1 - a12 * x2_k) / a11;
	x2_k_1 = (b2 - a21 * x1_k) / a22;


	while (fabs(x1_k_1 - x1_k) >= epsilon || fabs(x2_k_1 - x2_k) >= epsilon)
	{
		x1_k = x1_k_1;
		x2_k = x2_k_1;
		x1_k_1 = (b1 - a12 * x2_k) / a11;
		x2_k_1 = (b2 - a21 * x1_k) / a22;
	}

	cout << "x_1 = " << x1_k_1 << "   " << "x_2 = " << x2_k_1 << endl;
}

/*
4)
	a)如果想要利用上方程的解，可以使用引用传参或指针传参的方法从main()函数中传入两个由于接收方程的解的变量
	main(): 
	double x1, double x2;

	Jacobi: 
	void Jacobi(..., double & x1, double & x2)
	{
	...
		while{...}
		x1 = x1_k_1;
		x2 = x2_k_1;
	}
	b)函数开头通过判断输入数据的合法性避免/0和方程无解，此外，还可以通过规定函数迭代的次数上限判断方程的解是否在收敛的情况下

*/