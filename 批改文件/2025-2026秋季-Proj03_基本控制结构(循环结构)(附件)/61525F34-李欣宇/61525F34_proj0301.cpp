#include <iostream>
using namespace std;

int main()
{
	// 定义循环次数为18
	const int num = 18;

	// 观察规律发现，第 n + 1 个数的分子为第 n 个数的分子分母之和，分母为第 n 个数的分子
	double numerator = 2;		// 初始分子
	double denominator = 1;		// 初始分母
	double sum = 0;				// 初始数列总和
	for (int count = 1; count <= num; count++)
	{
		sum += numerator / denominator;
		cout << sum << "\t";

		// 判断实现每行输出6个计算结果
		if (count % 6 == 0)
		{
			cout << endl;
		}

		// 这里我们引入临时变量，进行数列的递推
		double temp = numerator;
		numerator += denominator;
		denominator = temp;
	}
}