#include <iostream>
#include <cmath>
#include <cstdlib>
#include <ctime>
using namespace std;

// 利用随机数产生a~b之间的随机数
double rnd(double a, double b) {
    // rand()生成[0,RAND_MAX]的整数，转换为[0,1)的浮点数
    return a + (b - a) * (rand() / (double)RAND_MAX);
}

// 定义函数f(x) = arctan(x) + e^x
double f(double x) {
    return atan(x) + exp(x);
}

// 解方程f(x)=0，eps为精度
double Solve(double eps) {
    double up = 0, down = -1;  // 搜索区间[-1, 0]
    double root = rnd(down, up);  // 随机生成初始根
    // 循环直到f(root)的绝对值小于精度
    while (fabs(f(root)) > eps) {
        root = rnd(down, up);  // 重新生成随机根
    }
    return root;
}

int main() {
    srand((unsigned int)time(0));  // 设置随机种子（避免每次运行结果相同）
    double eps = 1e-4;             // 精度要求10^-4
    double x = Solve(eps);         // 求解方程根
    // 输出结果
    cout << "The solution to the equation is: " << x << endl;
    return 0;
}
//02 可能出现运行时间长或者精度过高可能陷入无限循环的过程