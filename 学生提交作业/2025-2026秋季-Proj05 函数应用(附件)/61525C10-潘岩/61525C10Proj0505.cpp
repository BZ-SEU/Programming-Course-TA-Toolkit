#include <iostream>
#include <cmath>
#include <cstdlib>
#include <ctime>
using namespace std;

// 生成a~b之间的随机数
double rnd(double a, double b) {
    return a + (b - a) * (rand() * 1.0 / RAND_MAX);
}

// 定义函数f(x) = arctanx + e^x
double f(double x) {
    return atan(x) + exp(x);
}

// 解方程f(x)=0，eps为精度
double Solve(double eps) {
    //求方程在[0,1]区间的根
    double up = 0, down = -1; 
    double root = rnd(down, up);
    while (fabs(f(root)) > eps) {
        root = rnd(down, up);
    }
    return root;
}

int main() {
    srand((unsigned int)time(0));  // 设置随机种子
    double x = Solve(1e-4);        // 精度10^-4
    cout << "The solution to the equation is: " << x << endl;
    return 0;
}