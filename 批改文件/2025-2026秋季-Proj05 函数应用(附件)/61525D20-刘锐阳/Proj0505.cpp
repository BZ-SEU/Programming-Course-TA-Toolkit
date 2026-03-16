#include<iostream>
#include<cmath>
#include<cstdlib>
using namespace std;
double rnd(double a, double b) {
	double random = (double)rand() / RAND_MAX;
	return a + random * (b - a);
}
double f(double x) {
	return atan(x) + exp(x);
}
double solve(double eps) {
	double up = 0, down = -1;
	double root = rnd(down, up);
	while (fabs(f(root)) > eps) {
		root = rnd(down, up);
	}
	return root;
}
int main() {
	srand((unsigned int)time(0));
	double eps = 1e-4;
	double x = solve(eps);
	cout << "the solution to the question is:" << x << endl;
	return 0;
}
//若改为1e-8，效率太低，每个搜索点之间相差都很小，可能会导致搜索次数过多，甚至陷入死循环。对于rand函数生成的随机数精度也有限，达不到1e-8
//其他问题：这个代码是基于完全随机的抽取，不确定性太高。并且可能在这个区间里面没有解而陷入无限循环。
//修改思路：采用牛顿法，二分法等其他方法，并设置最大迭代上限，这样可以提高算法的效率。
//大致描述：先确定端点是-1，0；然后计算f(0.5),f(1),f(0);看f(0.5)d的符号与谁相反，再去计算0.5和这个端点的中值，以此类推。