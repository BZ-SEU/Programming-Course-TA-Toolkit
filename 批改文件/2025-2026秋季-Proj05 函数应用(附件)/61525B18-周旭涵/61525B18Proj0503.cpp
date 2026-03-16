#include<iostream>
#include<cmath>
using namespace std;
void swap1(double& a, double& b)
{
	double temp = a;
	a = b;
	b = temp;
}
double f(double x)
{
	double y = 1.0 / x;
	return y;
}
int integral_trapez(double a, double b, double eps, double& result)
{
	double result1;
	double result1_ = 0;
	int x = 1;
	do
	{
		result1 = result1_;
		result1_ = 0;
		double h = (b - a) / x;
		for (double i = a + h; i <= b; i += h)
		{
			result1_ = result1_ + (f(i) + f(i - h)) * h/2;
		}
		x *= 2;
	} while (fabs(result1_ - result1) >= eps);
	result = result1_;
	return x/2;
}
int main()
{
	double a = 1, b[7] = { 3, 0, 10.65, 0.25, 10000, 1, -1 };
	for (int i = 0; i < 7; i++)
	{
		double result = 0;
		if (b[i]<=0)
		{
			cout << '[' << a << ',' << b[i] << ']'<<'\t' << "积分值:无解" << endl;
		}
		else if (a == b[i])
		{
			cout << '[' << a << ',' << b[i] << ']'<<'\t' << "积分值:0"<< '\t' << "分割数:1" << endl;
		}
		else if (a > b[i])
		{
			swap(a, b[i]);
			double t = integral_trapez(a, b[i], 1e-3, result);
			cout << '[' << a << ',' << b[i] << ']\t' << "积分值:" << -1*result << '\t' << "分割数:" << t << endl;
		}
		else 
		{
			double t = integral_trapez(a, b[i], 1e-3, result);
			cout << '[' << a << ',' << b[i] << ']\t' << "积分值:" << result << '\t' << "分割数:" << t << endl;
		}
	}
	system("pause");
	return 0;
}

//因为integral_trapez 函数仅能返回一个值，而我们需要两个函数运行的结果。故使用引用类型来返回result值，以此在main函数中可以进行调用。

//使用递推算法而非递归算法来减少对函数的引用，提高了代码运行的效率。

//基本思想：通过对分割数的循环递推来求得满足求解精度的积分值。后在main函数中讨论a，b[i],0的大小关系进一步分类对函数求积分。
