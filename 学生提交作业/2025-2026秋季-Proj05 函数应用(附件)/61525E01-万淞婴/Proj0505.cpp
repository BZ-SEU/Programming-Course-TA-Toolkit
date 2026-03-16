#include <iostream>
#include<cstdlib>
#include<ctime>
#include<cmath>
using namespace std;
double rnd(double a, double b) {
	
	int random_int = rand();
	double randomab = static_cast<double>(random_int) / RAND_MAX * (b - a) + a;
	return randomab;
}

double f(double x) {
	return atan(x) + exp(x);
}
double Solve(double eps) {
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
	double x = Solve(eps);
	cout << "The solution to the equation is:" << x << endl;
	return 0;
}
//出现循环次数过大算不出结果
//改进：函数单调增，设置一个最大循环次数，若是超过则，先用二分法缩小根的区间，调整up和down；直到可以算出答案