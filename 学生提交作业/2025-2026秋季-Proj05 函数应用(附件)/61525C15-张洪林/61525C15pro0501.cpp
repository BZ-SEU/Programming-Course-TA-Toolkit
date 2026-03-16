#include <iostream>
#include <cmath>
using namespace std;
void jacobi(double a11, double a12, double b1, double a21, double a22, double b2) {
    double x1 = 0, x2 = 0;  // 初始迭代值
    double x1_new, x2_new;
    double eps = 1e-6;      // 迭代误差

    do {
        double x1_old = x1;
        double x2_old = x2;
        x1_new = (b1 - a12 * x2_old) / a11;
        x2_new = (b2 - a21 * x1_old) / a22;

        // 更新迭代值
        x1 = x1_new;
        x2 = x2_new;

        // 判断是否满足误差要求
    } while (fabs(x1_new - x1) > eps || fabs(x2_new - x2) > eps);

    // 输出结果
    cout << "x1=" << x1 << " x2=" << x2 << endl;
}

int main() {
    double a11, a12, b1, a21, a22, b2;
    // 从键盘输入方程组系数
    cout << "请输入方程组系数";
    cin >> a11 >> a12 >> b1 >> a21 >> a22 >> b2;
    // 调用Jacobi函数求解
    jacobi(a11, a12, b1, a21, a22, b2);
    return 0;
}
//