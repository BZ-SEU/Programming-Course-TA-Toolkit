//采用随机搜索法，求方程 𝑓(𝑥) = arctan𝑥 + 𝑒^x = 0  的在[-1, 0]的根。
#include<iostream>
#include<cmath>
#include<cstdlib>
#include<ctime>
//利用随机数产生系统函数, 求取a ~ b之间随机数 
double rnd(double a, double b) {
	double result;
	result = a+(b-a)*static_cast<double>(rand()) / RAND_MAX;
	return result;
}
//定义f(x) 
double f(double x) {
	return atan(x) + exp(x);
}
//解方程f(x) = 0，其中eps表示精度 
double Solve(double eps) {
	//求方程 f(x) = 0 在：[-1,0]区间的根  
	double up = 0, down = -1;   //随机数的上下界 
	double root = rnd(down, up);
	while (fabs(f(root)) > eps) {
		root = rnd(down, up);   //重新产生根  
	}
	return root;
}

int main() {
	//随机种子 
	srand((unsigned int)time(0));
	//解方程, 精度为 1e-4 
	double x=Solve(1e-4);
	//输出结果 
	std::cout << "The solution to the equation is: " << x << std::endl;
	return 0;
}
/*
* 1.求解精度改为1e-8：精度要求过高，找不到根，
***原因在于生成的随机数很难落在满足精度的位置，迭代不收敛
* 2.代码存在的问题：.随机搜索效率低，可能出现找不到根或找不全根的情况   
***精度要求不够高
* 修改思路：将随机搜索法修改为二分法
* 算法描述：先确定区间[a,b]，精度要求eps，
* 每次迭代区间长度减半，区间长度<eps时停止
*/