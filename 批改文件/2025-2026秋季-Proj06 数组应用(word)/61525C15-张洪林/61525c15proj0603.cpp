#include <iostream>
#include <cmath>
#include <cstdlib>
#include <ctime>
using namespace std;
double rnd(double a, double b) {
    return a + rand() * 1.0 / RAND_MAX * (b - a);
}
void CreateData(double data[]) {
    double last4Raw[4] = { 0.0 }; 
    for (int n = 0; n < 100; ++n) {
        // 生成随机数
        double s_n = sin(n / 50.0) + 0.1 * rnd(-1.0, 1.0);
            if (n == 0) {
            // n=0时：生成5个s(0)，取平均值作为滤波结果
            double sum = 0.0;
            for (int i = 0; i < 5; ++i) {
                sum += sin(0.0 / 50.0) + 0.1 * rnd(-1.0, 1.0);
            }
            data[n] = sum / 5.0;
        }
        else {
            // n>0时：当前s(n) + 前4个原始信号，取平均值
            double sum = s_n;
            for (int i = 0; i < 4; ++i) {
                sum += last4Raw[i];
            }
            data[n] = sum / 5.0;

            // 更新最近4个原始信号
            for (int i = 0; i < 3; ++i) {
                last4Raw[i] = last4Raw[i + 1];
            }
            last4Raw[3] = s_n;
        }
    }
}
double Mean(double data[], int size) {
    double sum = 0.0;
    for (int i = 0; i < size; ++i) {
        sum += data[i];
    }
    return sum / size;
}
double Variance(double data[], int size) {
    double mean = Mean(data, size); // 先求均值
    double sum = 0.0;
    for (int i = 0; i < size; ++i) {
        sum += pow(data[i] - mean, 2);
    }
    return sum / (size - 1); // 样本方差除以N-1
}
double StdDeviation(double data[], int size) {
    double variance = Variance(data, size); // 先求方差
    return sqrt(variance); // 标准差是方差的平方根
}

int main() {
    srand(static_cast<unsigned int>(time(nullptr))); // 初始化随机数

    double signal[100];
    CreateData(signal); // 生成滤波后的信号序列

    // 输出信号的统计结果
    double mean = Mean(signal, 100);
    double variance = Variance(signal, 100);
    double stdDev = StdDeviation(signal, 100);

   cout << "信号序列统计结果：" << endl;
    cout << "均值：" << mean << endl;
    cout << "方差：" << variance << endl;
    cout << "标准差：" << stdDev << endl;

    // 输出前5个信号
    cout << "\n前5个滤波后的信号：" << endl;
    for (int i = 0; i < 5; ++i) {
      cout << "n=" << i << "：" << signal[i] << endl;
    }

    return 0;
}

// 题目中要求以注释的方式说明每个函数的功能、参数、返回值！！