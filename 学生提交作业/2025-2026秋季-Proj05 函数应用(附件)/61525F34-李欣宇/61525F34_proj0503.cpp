#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

double f(double x); // 被积分函数的声明

int integral_trapez(double a, double b, double eps, double& result); // 梯形积分法计算积分函数的声明

int main()
{
	// 初始化数据
	double a{ 1 }, eps{ 1e-3 };
	double bs[] = { 3, 0, 10.65, 0.25, 10000, 1, -1 };

	for (int index = 0; index < sizeof(bs) / sizeof(bs[0]); index++)
	{
		double b{ bs[index] }, result;
		int n;

		cout << "[" << a << ", " << b << "]  ";

		// 对输入的数据进行筛选
		if (a <= 0 || b <= 0)
		{
			cout << "\t积分值：无解" << endl;;
			continue;
		}

		// 计算积分结果
		n = integral_trapez(a, b, eps, result);
		
		cout << "\t积分值：" << result << "    \t分割数：" << n << endl;
	}
}

// 被积分函数的实现
double f(double x)
{
	return 1.0 / x;
}

// 梯形积分法计算积分函数的实现
int integral_trapez(double a, double b, double eps, double& result)
{
	int n = 1; // 分割数
	double length = b - a; // 梯形的初始宽度
	double initial_result; // 分割数增加前的积分结果
	double new_result = 0.5 * length * (f(a) + f(b)); // 分割数增加后的新积分结果

	do
	{
		initial_result = new_result; // 积分结果递推

		n *= 2; // 分割数增肌
		length = fabs(b - a) / n; // 分割后每个梯形的宽度

		// 计算分割后梯形的总面积(所有底之和乘以高)
		new_result = 0.5 * (f(a) + f(b));
		for (int count = 1; count <= n; count++)
		{
			double delta = a + count * length;
			new_result += f(delta);
		}
		new_result *= length;

	} while (fabs(new_result - initial_result) > eps);

	result = new_result;
	return n;
}

/*
1) result 使用引用传参的原因是：函数作用后需要得到积分结果和分割数两个数据，返回值只能有1个，所以需要通过引用传参的方式接受另一个数据

2) 从最小分割数开始，每次加倍分割数；利用前一次计算结果，避免重复计算；当精度满足要求时立即停止，避免不必要的计算
*/