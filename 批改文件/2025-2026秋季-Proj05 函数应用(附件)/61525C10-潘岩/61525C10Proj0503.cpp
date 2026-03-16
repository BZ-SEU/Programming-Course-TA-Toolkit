#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

// 被积函数 f(x) = 1/x
double f(double x) {
    return 1.0 / x;
}

// 梯形积分法计算定积分
// 参数：a-积分下限，b-积分上限，eps-精度，result-积分结果（引用传出）
// 返回值：达到精度所需的分割数
int integral_trapez(double a, double b, double eps, double& result) {
    // 检查区间是否有效（第一象限）
    if (a <= 0 || b <= 0) {
        return -1; // 无效区间标记
    }

    // 初始化分割数n=1，计算初始梯形面积和
    int n = 1;
    double h = (b - a) / n; // 步长
    double sum = 0.5 * (f(a) + f(b)); // 初始和（端点值）
    double current = sum * h; // 当前积分值

    // 迭代增加分割数（n=1,2,4,8...）直到满足精度
    while (1) {
        n *= 2; // 分割数翻倍
        h = (b - a) / n; // 步长减半
        double new_sum = sum; // 继承上一次的端点和

        // 新增中间点的函数值之和，中间要被算两次，不用/2 直接加即可
        for (int i = 1; i < n; i += 2) {
            double x = a + i * h;
            new_sum += f(x);
        }

        // 计算新的积分值
        double new_current = new_sum * h;

        // 检查精度是否满足（前后两次结果误差）
        if (fabs(new_current - current) < eps) {
            // 根据区间位置调整符号（0<b<a时结果为负）
            if (b >= a) result = new_current;
            else result=-new_current;
            return n;
        }

        // 更新迭代变量
        sum = new_sum;
        current = new_current;
    }
}

int main() {
    // 测试用例：积分下限a=1，上限b分别为指定值
    double a = 1.0;
    double b_values[] = { 3.0, 0.0, 10.65, 0.25, 10000.0, 1.0, -1.0 };
    double eps = 1e-3; // 精度要求

    for (int i = 0; i < 7; i++) {
        double b = b_values[i];
        double result;
        int n = integral_trapez(a, b, eps, result);

        // 输出格式：[a, b] 积分值: ... 分割数: ...
        cout << "[" << fixed << setprecision(2) << a << ", " << b << "] ";
        if (n == -1) {
            cout << "积分值: 无解" << endl;
        }
        else {
            cout << "积分值: " << fixed << setprecision(6) << result << " 分割数: " << n << endl;
        }
    }

    return 0;
}

/*
a)为了直接将积分值传递出来，直接调用，而n已经返回，不能同时返回两个变量
b)递推思路，后一个的面积可以由前一个的梯形和求出来 翻倍思路，分割数每次*2 增加效率
*/