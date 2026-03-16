#include <iostream>
#include <cstdlib>
#include <ctime>
#include <iomanip>

using namespace std;

// 卷积函数：实现卷核与特征信号的卷积操作
double* conv(double* fs, double* flt, int fm_w, int fm_f , int fm_s) {
    // 计算新特征的长度
    int new_w = (fm_w - fm_f) / fm_s + 1;
    // 动态分配新特征数组
    double* new_feature = new double[new_w];

    // 滑动窗口计算卷积
    for (int i = 0; i < new_w; ++i) {
        double sum = 0.0;
        int start = i * fm_s; // 当前窗口的起始位置
        for (int j = 0; j < fm_f; ++j) {
            sum += flt[j] * fs[start + j];
        }
        new_feature[i] = sum;
    }

    return new_feature;
}

int main() {
    /*int f = 5;
    double* filter = new double[f] {-2.5, 0, 1, 0, 1.5};*/
    int f = 4;
    double* filter = new double[f] {-2.5, 0, 1, 1.5};

    int w = 20;
    double* feature = new double[w];

    //srand(time(0)); // 随机种子
    for (int i = 0; i < w; ++i) {
        feature[i] = rand() % 20 + 1; // 1~20的整数
    }

    int s = 2;
    double* new_feature = conv(feature, filter, w , f, s);
    int new_w = (w - f) / s + 1; // 新特征长度


    cout << "卷积核：" << endl;
    for (int i = 0; i < f; ++i) {
        cout << filter[i] << "  ";
    }
    cout << endl;
    cout << "特征信号：" << endl;
    for (int i = 0; i < w; ++i) {
        cout << left << setw(4) << feature[i];
        if ((i + 1) % 10 == 0) cout << endl;
    }
    cout << endl;
    cout << "卷积后的特征值：" << endl;
    for (int i = 0; i < new_w; ++i) {
        cout << new_feature[i] << "   ";
    }
    cout << endl;

    delete[] filter;
    delete[] feature;
    delete[] new_feature;

    return 0;
}