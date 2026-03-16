#include<iostream>
#include<cmath>
#include<ctime>
using namespace std;
//利用随机数产生系统函数，求取a~b之间随机数
double rnd(double a, double b) {
	return a + (b - a) * ((double)rand() / RAND_MAX);
}
//定义f(x)
double f(double x) {
	return atan(x) + exp(x);
}
//解方程f(x)=0,其中eps表示精度；
double Solve(double eps) {
	//求方程f(x)=0在[-1,0]区间的根
	double up = 0, down = -1;     //随机数的下界
	double root = rnd(down, up);
	while (fabs(f(root) > eps)) {
		root = rnd(down, up);    //重新产生根
	}
	return root;
}
int main() {
	//随机种子
	srand((unsigned int)time(0));
	//解方程，精度为1e-4;
	double x = Solve(1e-4);
	//输出结果
	cout << "The solution to the question is:" << x << endl;
	return 0;
}
//运行搜索的时间大大增加；
//由于根的搜索存在随机性，不同运行时可能会有不同的结果
//还可以用二分法来进行求解