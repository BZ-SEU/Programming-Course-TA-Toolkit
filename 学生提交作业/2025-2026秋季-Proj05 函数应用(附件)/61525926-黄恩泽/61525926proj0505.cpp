#include <iostream>
#include<cmath>
#include <ctime>
using namespace std;

//利用随机数产生系统函数, 求取a ~ b之间随机数 
double rnd(double a, double b) {
    double r = a + (b - a) * (rand() % 100000000) / 100000000;
    return r;
}

//定义f(x) 
double f(double x) {
    double result = atan(x) + exp(x);
    return result;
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
    double x = Solve(1e-4);

    //输出结果 
    std::cout << "The solution to the equation is: " << x << std::endl;
    return 0;
}