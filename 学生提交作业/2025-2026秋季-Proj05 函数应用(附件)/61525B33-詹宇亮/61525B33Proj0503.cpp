#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

// 被积函数：f(x) = 1/x
double f(double x) {
    if (x == 0) {
        cerr << "错误：x 不能为 0！" << endl;
        return 0;
    }
    return 1.0 / x;
}

// 梯形法积分：返回达到精度所需的分割数
// 参数：a, b: 积分区间；eps: 精度要求；result: 积分结果（引用传参）
int integral_trapez(double a, double b, double eps, double& result) {
    // 边界检查
    if (b <= 0 || a <= 0) {
        cout << "无解：积分区间包含非正数或零点。" << endl;
        result = 0;
        return -1;
    }
    if (b < a) {
        cout << "积分区间反向，结果为负值。" << endl;
        swap(a, b);
        bool reversed = true;
    }
    else {
        bool reversed = false;
    }

    // 初始化
    int n = 1;  // 分割数
    double sum_prev = 0.0;  // 上一次积分值

    while (true) {
        double h = (b - a) / n;  // 步长
        double sum = 0.5 * (f(a) + f(b));  // 首尾项

        // 中间点求和
        for (int i = 1; i < n; ++i) {
            sum += f(a + i * h);
        }
        sum *= h;

        // 如果是反向积分，则取负
        if (b < a) {
            sum = -sum;
        }

        // 检查是否收敛
        if (n == 1) {
            sum_prev = sum;
        }
        else {
            double error = abs(sum - sum_prev);
            if (error < eps) {
                result = sum;
                return n;
            }
            sum_prev = sum;
        }

        // 倍增分割数
        n *= 2;
    }
}

int main() {
    double a, b, eps;
    double result;

    cout << "请输入积分区间 [a, b] 和精度 eps: ";
    cin >> a >> b >> eps;

    int n = integral_trapez(a, b, eps, result);

    if (n != -1) {
        cout << "积分结果: " << fixed << setprecision(8) << result << endl;
        cout << "分割数: " << n << endl;
    }

    return 0;
}