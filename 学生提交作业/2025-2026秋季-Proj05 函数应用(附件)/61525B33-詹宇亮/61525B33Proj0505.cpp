#include <iostream>
#include <cmath>
#include<iomanip>
using namespace std;

// 随机数生成函数：在 [a, b] 区间内产生一个随机数
double rnd(double a, double b) {
    // 使用 rand() 生成 [0, RAND_MAX] 的整数
    double r = (double)rand() / RAND_MAX;  // 转换为 [0,1) 的浮点数
    return a + r * (b - a);  // 映射到 [a,b]
}

// 定义被求解的函数 f(x) = arctan(x) + exp(x)
double f(double x) {
    return atan(x) + exp(x);
}

// 随机搜索法求方程 f(x) = 0 的根
// eps: 精度要求，如 1e-4
double Solve(double eps) {
    double up = 0.0;      // 上界
    double down = -1.0;   // 下界
    double root;

    // 设置最大尝试次数，防止无限循环
    const int max_attempts = 100000;
    int attempts = 0;

    do {
        root = rnd(down, up);
        attempts++;
        if (attempts >= max_attempts) {
            cerr << "警告：达到最大尝试次数，可能未找到足够精确的根。" << endl;
            break;
        }
    } while (fabs(f(root)) > eps);

    return root;
}

int main() {
    // 初始化随机种子
    srand((unsigned int)time(0));

    // 求解方程，精度为 1e-4
    double eps = 1e-4;
    double solution = Solve(eps);

    // 输出结果
    cout << "The solution to the equation is: " << fixed << setprecision(6) << solution << endl;

    return 0;
}