#include <iostream>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <vector>
using namespace std;
// 产生[a, b]间的随机实数
double rnd(double a, double b) {
    return a + rand() * 1.0 / RAND_MAX * (b - a);
}

// 实现信号的生成和滤波，产生100个经过滤波的数字的信号序列
vector<double> CreateData() {
     vector<double> signal(100);
     vector<double> buffer;
    for (int n = 0; n < 100; ++n) {
        double z = rnd(-1, 1);
        double sn = sin(n * M_PI / 50) + 0.1 * z;
        if (n == 0) {
            for (int i = 0; i < 5; ++i) {
                buffer.push_back(sn);
            }
            double sum = 0;
            for (double num : buffer) {
                sum += num;
            }
            signal[0] = sum / 5;
        }
        else {
            buffer.push_back(sn);
            if (buffer.size() > 5) {
                buffer.erase(buffer.begin());
            }
            double sum = 0;
            for (double num : buffer) {
                sum += num;
            }
            signal[n] = sum / buffer.size();
        }
    }
    return signal;
}

// 求一组信号的均值
double Mean(const vector<double>& signal) {
    double sum = 0;
    for (double num : signal) {
        sum += num;
    }
    return sum / signal.size();
}

// 求一组信号的方差
double Variance(const vector<double>& signal) {
    double mean = Mean(signal);
    double sumSquaredDiff = 0;
    for (double num : signal) {
        sumSquaredDiff += pow(num - mean, 2);
    }
    return sumSquaredDiff / (signal.size() - 1);
}

// 求一组信号的标准差
double StdDeviation(const vector<double>& signal) {
    return sqrt(Variance(signal));
}
