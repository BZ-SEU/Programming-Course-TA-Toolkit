#include<iostream>
#include<cmath>
#include<cstdlib>
#include<ctime>
using namespace std;
//利用随机数产生系统函数, 求取a ~ b之间随机数
double rnd(double a, double b) {
	double random_number = ((double)rand() / RAND_MAX) * (b - a) + a;
	return random_number;
}
//定义f(x)
double f(double x) {
	return atan(x) + exp(x);
}
//解方程f(x) = 0，其中eps表示精度
double Solve(double eps) {
	//求方程 f(x) = 0 在：[-1,0]区间的根 
	double up = 0, down = -1; //随机数的上下界
	double root = rnd(down, up);
	while (fabs(f(root)) > eps) {
		root = rnd(down, up); //重新产生根
	}
	return root;
}
int main() {
	//随机种子
	srand((unsigned int)time(0));
	//解方程, 精度为 1e-4 
	double eps = 1e-4;
	double x = Solve(eps);
	//输出结果
	cout << "The solution to the equation is: " << x << std::endl;
	return 0;
}
/*若精度改为1e-8，由于double型精度限制导致无法得到满足条件的根；
问题：每次都要产生独立的随机数，代码效率较低，极端情况甚至可能搜索不到根
可以采用二分法，每次缩小区间，在新的区间内搜索根*/