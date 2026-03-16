#include<iostream>
#include<cmath>
#include<iomanip>
using namespace std;

void Jacobi(double a11, double a12, double b1, double a21, double a22, double b2) {
    const double eps = 1e-6;
    double x1 = 0.0, x2 = 0.0;  // 初始值
    double x1_, x2_;
    int max_iter = 1000;  // 设置最大迭代次数
    int iter = 0;

    do {
        x1_ = (b1 - a12 * x2) / a11; //应用迭代公式
        x2_ = (b2 - a21 * x1) / a22;
        double error1 = fabs(x1_ - x1); //误差
        double error2 = fabs(x2_ - x2);
        double max_error = (error1 > error2) ? error1 : error2;
        x1 = x1_; //更新
        x2 = x2_;
        iter++;

        if (max_error < eps || iter >= max_iter) {    // 收敛或达到最大迭代次数
            break;
        }
    } while (true);

    cout << "x1 = " << round(x1 * 100) / 100 << " ";   //按示例保留了2位小数
    cout << "x2 = " << round(x2 * 100) / 100 << endl;
}
int main() {
    cout << "请按顺序输入第一个方程与第二个方程的系数：" << endl;
    double a11, a12, b1, a21, a22, b2;
    cin >> a11 >> a12 >> b1 >> a21 >> a22 >> b2;
    Jacobi(a11, a12, b1, a21, a22, b2);

    return 0;
}

//改进方案：暂时思路不是很清晰
//提高性能：1.设置了最大迭代次数，防止无限循环 2.可以改进为检查一下系数是否为0