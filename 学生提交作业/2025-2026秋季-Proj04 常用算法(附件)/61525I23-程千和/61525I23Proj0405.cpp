#include<iostream>
#include<cmath>
const int MAXITER = 100;
const double EPS = 1E-5;
int main()
{
	double x = 1; //求解x，迭代初值𝑥0设置为1
	double x_ = x; //上一次迭代的x值
	for (int n = 0; n < MAXITER; ++n)
	{
		x -=(x*x+10*cos(x))/(2*x-10*sin(x)); //迭代公式
		
		if (abs(x-x_) < EPS) break;
		x_ = x;
	}
	std::cout << "x = " << x << std::endl;
	return 0;
}
