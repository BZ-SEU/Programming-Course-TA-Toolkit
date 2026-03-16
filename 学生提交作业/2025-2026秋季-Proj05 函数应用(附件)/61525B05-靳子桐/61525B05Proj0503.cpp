#include<iostream>
#include<cmath>
#include <iomanip>
using namespace std;

double f(double x) {
    return 1.0 / x;   //f(x)=1/x
}
int integral_trapez(double a, double b, double eps, double& result) {
    // 检查输入有效性
    if (b <= 0 || a <= 0) {
        result = 0;  // 无解，设为0
        return 0;
    }

    int n = 1;  // 初始分割数
    double previous_result, current_result;
    current_result = 0;

    do {
        previous_result = current_result;
        n *= 2;  

        double h = (b - a) / n; 
        current_result = (f(a) + f(b)) / 2.0;

        for (int i = 1; i < n; i++) { 
            double x = a + i * h;
            current_result += f(x);
        }
        current_result *= h;
        if (n > 1000000) break; 

    } while (fabs(current_result - previous_result) > eps);

    result = current_result;
    return n;
}

int main() {
    double a = 1.0;
    double b[7] = { 3, 0, 10.65, 0.25, 10000, 1, -1 };
    double eps = 1e-3;

    for (int i = 0; i < 7; i++) {
        double result;
        int n;

        cout << "[" << a << ", " << b[i] << "]\t积分值:\t";

        if (b[i] <= 0) {
            cout << "无解" << endl;
        }
        else {
            n = integral_trapez(a, b[i], eps, result);
            cout << setw(10) << result << "  ";
            cout << "分割数: " << setw(3) << n << endl;
        }
    }
    return 0;
}
//引用类型：函数需要返回两个值：积分结果result和分割数n
//效率：分割数加倍，利用上一次的计算结果