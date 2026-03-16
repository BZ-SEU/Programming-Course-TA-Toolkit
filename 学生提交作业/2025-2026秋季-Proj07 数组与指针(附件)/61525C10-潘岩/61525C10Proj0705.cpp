#include <iostream>
#include <cstdlib>
#include <ctime>
#include <iomanip>

using namespace std;

// 卷积函数：实现卷核与特征信号的卷积操作
double* conv(double* fs, double* flt, int fm_w, int fm_f, int fm_s) {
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
    int f = 3;
    double* filter1 = new double[f] {-5, 1, 0.5}; //判断上升
    double* filter2 = new double[f] {-1, 1, -1}; //判断毛刺

    int w = 27;
    double* feature = new double[w]{1, 1, 12, 14, 12, 10, 6, 20, 7, 5, 3, 2, 1, 1, 10, 
        14, 13, 12, 12, 12, 9, 7, 17, 1, 1, 1, 0 };
   
    int s = 1;
    double* new_feature1 = conv(feature, filter1, w, f, s);
    double* new_feature2 = conv(feature, filter2, w, f, s);
    int new_w = (w - f) / s + 1; // 新特征长度


    cout << "特征信号：" << endl;
    for (int i = 0; i < w; ++i) {
        cout << left << setw(4) << feature[i];
        if ((i + 1) % 10 == 0) cout << endl;
    }

    cout << endl;
    //检测上升节点
    for (int i = 0; i < new_w; i++)
    {
        if (new_feature1[i] > 10) cout << "在" << i << "位置，检测到【上升】信号" << endl;
    }
    //检测毛刺节点
    for (int i = 0; i < new_w; i++)
    {
        if (new_feature2[i] > 6) cout << "在" << i << "位置，检测到【毛刺】信号" << endl;
    }
    delete[] filter1;
    delete[] filter2;
    delete[] feature;
    delete[] new_feature1;
    delete[] new_feature2;
    return 0;
}