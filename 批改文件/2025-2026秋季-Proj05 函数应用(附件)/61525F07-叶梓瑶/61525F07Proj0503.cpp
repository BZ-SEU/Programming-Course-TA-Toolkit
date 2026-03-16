//梯形积分法求定积分
#include<iostream>
#include<cmath>
#include<iomanip>
using namespace std;
int integral_trapez(double a, double b, double eps, double& result);  //计算积分的函数
double f(double x);  //被积函数
int main()
{
	int sep_;
	double a = 1, b[7] = { 3, 0, 10.65, 0.25, 10000, 1, -1 }, result = 0;
	for (int i = 0; i < 7; i++)
	{
		cout << "[" << a << "," << "\t" << b[i] << "]"<<'\t';  //输出进行积分的区间
		if (b[i] <= 0 || a <= 0)
			cout << "积分值："<<setw(10)<<"无解"<<endl;
		else
		{		
			sep_ = integral_trapez(a, b[i], 1e-3, result);
			cout<<setw(5) << "积分值：" <<setw(10)<< result << '\t' << "分割数：" << sep_ << endl;
		}
	}
	return 0;
}
/*
@param a 积分区间上界
@param b 下界
@param eps 求解精度 1e-3
@param result 积分结果
*/
int integral_trapez(double a, double b, double eps, double &result)
{
	int sep=1,sign=1;//@param sep 分割数，@param sign 用于0<b<a时输出负值
	double result_=0;//@param result_ 后一个结果
	do
	{
		result = result_;
		result_ = 0;
		if (a > b)
		{
			double t;
			t = a, a = b, b = t;
			sign = -1;
		}//在函数内部交换ab，用于正确计算定积分结果result_，同时不影响区间的输出
		double step = (b - a) / sep;//@param step 分割出的区间长度
		for (int i = 0; i < sep; i++)	
			result_+= 0.5 * step * (f(a + i * step) + f(a + (i + 1) * step));
		sep *= 2;
	} while (fabs(result_ - result) > eps);
	sep /= 2;
	result = sign*result_;
	return sep;
}
//被积分函数
double f(double x)
{
	return 1 / x;
}
/*
* 1.参数result采用引用类型，是由于函数的返回值只有一个，且为分割数，但同时又要输出积分结果
* 2.提高效率：当积分无解时，在主函数中直接判断，无需调用函数
* 算法的基本思想：1.外部循环，在定积分的计算未达到精确度时进行
* 2.内部循环：遍历每一个分割出的区间进行计算
* 3.最后返回分割数，利用引用变量保存计算结果
*/