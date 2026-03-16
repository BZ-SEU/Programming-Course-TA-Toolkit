#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

// Jacobi迭代法求解二元一次方程组
// 方程组形式：a11*x1 + a12*x2 = b1
//           a21*x1 + a22*x2 = b2
void Jacobi(double a11, double a12, double b1, double a21, double a22, double b2) {
    // 检查对角线元素是否为0（Jacobi迭代要求对角线元素非0）
    if (fabs(a11) < 1e-10 || fabs(a22) < 1e-10) {
        cerr << "对角线元素不能为0，无法使用Jacobi迭代法" << endl;
        return;
    }

    // 初始化迭代值，题目要求初始值均为0
    double x1 = 0.0, x2 = 0.0;
    double x1_new, x2_new;  // 存储新的迭代值
    double error;           // 迭代误差
    const double eps = 1e-6;  // 允许的误差范围
    const int maxn = 10000; //最大迭代次数
    int i = 0;
    // 迭代计算，直到误差小于阈值
    do {
        // 根据Jacobi迭代公式计算新值
        // 公式推导：x1 = (b1 - a12*x2)/a11
        //          x2 = (b2 - a21*x1)/a22
        x1_new = (b1 - a12 * x2) / a11;
        x2_new = (b2 - a21 * x1) / a22;
        i++;
        // 计算最大误差
        error = max(fabs(x1_new - x1), fabs(x2_new - x2));

        // 更新迭代值
        x1 = x1_new;
        x2 = x2_new;

    } while (error >= eps && i <= maxn);  // 误差满足条件时停止迭代

    // 输出结果，保留两位小数
    cout << fixed << setprecision(2);
    cout << "x1=" << x1 << " x2=" << x2 << endl;
}

int main() {
    // 定义变量存储方程组系数
    double a11, a12, b1, a21, a22, b2;

    // 从键盘输入系数
    cout << "请输入方程组系数(a11 a12 b1 a21 a22 b2)：" << endl;
    cin >> a11 >> a12 >> b1 >> a21 >> a22 >> b2;

    // 调用Jacobi函数求解
    Jacobi(a11, a12, b1, a21, a22, b2);

    return 0;
}

/*
设计思想说明：

 a) 关于函数设计的改进方案：
   原函数直接输出结果无法供后续使用，改进方案可以采用：
   使用引用参数，直接修改实参的值
   可以定义一个返回结构体的函数，结构体中包含x1和x2的解

 b) 提高代码性能的措施：
   增加了对角线元素非零检查，避免除法错误，提高健壮性
   使用了fabs处理浮点数绝对值，避免精度问题
   控制输出精度，使结果更规范
   增加迭代次数，保证安全
*/