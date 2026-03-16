#include<iostream>
#include<random>
#include<cstdlib>
#include<cmath>
#include<ctime>
using namespace std;


double rnd(double a, double b) {
	return a + (b - a) * (double(rand()) / RAND_MAX);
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
	cout << "The solution to the equation is: " << x << endl;


	return 0;
}
//（2）找不到解，运行过长，随机性太大
//  先用该方法粗略找根，再用递推等方法提高精度