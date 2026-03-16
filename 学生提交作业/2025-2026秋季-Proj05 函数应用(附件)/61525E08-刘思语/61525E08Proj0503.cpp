#include<iostream>
#include<cmath>
#include<iomanip>
using namespace std;
const double eps = 1e-3;
double f(double x) {
    return 1.0 / x;
}
int integral_trapez(double a, double b, double eps, double& result) {
    if (b <= 0 || a <= 0) {
        return 0;
    }
    double i = fabs(b - a);  // 初始步长
    double s = 0;            // 前一次结果
    int Partition = 1;       // 分割数
    result = 0.5 * i * (f(a) + f(b)); // 初始面积
    while (fabs(result - s) > eps ){
        s = result;          // 保存前一次结果
        result = 0;          // 重置当前结果
        double x1 = a;
        Partition *= 2;
        i /= 2;
        // 分割数加倍，步长减半
        for (int j = 0; j < Partition; j++) {
            result += (f(x1) + f(x1 + i)) * i / 2;
            x1 += i;
        }//计算梯形总面积
    } 
    return Partition ;    // 返回分割数
}

int main() {
    double a = 1;
    double b[7] = { 3, 0, 10.65, 0.25, 10000, 1, -1 };
    for (int i = 0; i < 7; ++i) {
        cout << "[" << a << "," <<'\t'<< b[i] << "]";
        if (b[i] <= 0 || a <= 0) {
            cout << "\t积分值：无解" << endl;
            continue;
        }
        double result = 0;  // 初始化
        int Partition_Number = integral_trapez(a, b[i], eps, result);//分割数
        if (b[i] < a) {
            result = -result;
        }
        cout << "\t积分值:" << result << "\t分割数：" << Partition_Number << endl;
    }
    return 0;
}
/*
a）因为函数需要返回两个值，其这样可以把result的值返回到最终的result中（这样好像就能解决我在第2题的问题了，但我已经写了就不想改了）
b）采用递推来算步长和面积。个人认为可能还能将重复的函数值记录，这样就不用重复算f（x），大概能提高效率*/