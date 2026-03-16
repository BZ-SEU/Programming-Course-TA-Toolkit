//随机搜索法求根
#include <iostream>
#include <cmath>
#include <ctime>

//利用随机数产生系统函数, 求取a ~ b之间随机数 
double rnd(double a, double b) {
    double randnum = rand() / (double)RAND_MAX;//产生一个随机数，并将其映射到[0，1]，储存为randnum;
    return a + (b - a) * randnum;//将[0，1]的randnum重新放大到[a，b]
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
    double x;
    const double epsilon = 1e-4;
    x = Solve(epsilon);



    //输出结果 
    std::cout << "The solution to the equation is: " << x << std::endl;
    return 0;
}