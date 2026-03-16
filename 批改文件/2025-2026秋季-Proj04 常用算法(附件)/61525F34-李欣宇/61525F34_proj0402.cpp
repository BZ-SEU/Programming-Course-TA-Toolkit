#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

/*
有形如：ax^3 + bx^2 + c^x + d 的一元三次方程。给出该方程中各项的系数 (a, b, c, d均为实数)，
并约定该方程存在三个不同实根，根的范围：[−10, 10]，且根与根之差的绝对值 ⩾ 1。
要求：
1) 采用二分法求解方程的根，精度为：|ax^3 + bx^2 + c^x + d| < 10^−6；
2) 输入方程系数 a, b, c, d，由小到大依次在同一行输出这三个实根 (根与根之间留有空格)；
3) 在代码中以注释的方式简述：
a) 正确性：你是如何考虑“方程的根在迭代区间的端点”情况的？
b) 效率：根据题目描述，对于该类型的一元三次方程，可以步长 1，遍历 [-10, 10] 区间，搜索根可能
存在的区间，再采用二分法求解。你采用了什么方法（或，还可以采用什么方法）提高效率？
*/

// 1. 用于计算一元三次函数值的函数
double f(double x, double a, double b, double c, double d)
{
	return a * x * x * x + b * x * x + c * x + d;
}

// 2. 二分法解方程的函数
double bisection(double min, double max, double a, double b, double c, double d)
{
	double mid, fmin{ f(min, a, b, c, d) }, fmax{ f(max, a, b, c, d) }, fmid;

	// a. 首先排除方程的根在迭代区间的端点的情况
	if (fabs(fmin) < 1e-6)
	{
		return min;
	}
	if (fabs(fmax) < 1e-6)
	{
		return max;
	}

	// b. 构建循环通过二分法求解
	while (fabs(fmax - fmin) > 1e-6)
	{
		mid = (max + min) / 2;
		fmid = f(mid, a, b, c, d);

		if (fabs(fmid) < 1e-6)
		{
			return mid;
		}

		if (fmin * fmid < 0)
		{
			max = mid;
			fmax = fmid;
		}
		else
		{
			min = mid;
			fmin = fmid;
		}
	}

	return (max + min) / 2;

}

int main()
{
	double a, b, c, d;
	double x[3];
	int index_x = 0;

	// 3. 通过键盘键入方程的系数 a, b, c, d
	cout << "请输入一元三次方程的系数(a b c d): ";
	cin >> a >> b >> c >> d;

	// 4. 构建循环在[-10, 10]区间内遍历方程的根
	for (double x1 = -10; x1 < 10 && index_x <= 2; x1++)
	{
		double x2 = x1 + 1;
		double y1 = f(x1, a, b, c, d);
		double y2 = f(x2, a, b, c, d);

		// a. a)正确性 判断左端点是否为方程的根
		if (fabs(y1) < 1e-6)
		{
			x[index_x++] = x1;
			continue;
		}

		// b. 判断区间内是否有根
		if (y1 * y2 < 0)
		{
			x[index_x++] = bisection(x1, x2, a, b, c, d);
		}
	}

	// c. 判断10是否为方程的根
	if (f(10, a, b, c, d) < 1e-6)
	{
		x[index_x++] = 10;
	}

	// 5. 输出最终求根的结果
	cout << fixed << setprecision(5);
	if (index_x < 3)
	{
		cout << "您输入的方程在区间[-10, 10]间无三个根！";
		return 1;
	}

	for (int index = 0; index <= 2; index++)
	{
		cout << x[index] << setw(10);
	}
	return 0;
}

/*
b) 效率：根据题目描述，对于该类型的一元三次方程，可以步长1，遍历[-10,  10]区间，
搜索根可能存在的区间，再采用二分法求解。你采用了什么方法（或，还可以采用什么方法）
提高效率？

代码中在找到三个根后结束寻找，避免多余的无效循环
*/