#include <iostream>
#include <cstdlib>
#include <cmath>
#include <iomanip>
using namespace std;

/**
 * @brief 将卷积后的新特征存储在动态数组中，并将该数组首地址做为函数的返回值
 * @param fs 原始特征信号在内存空间中存放的首地址
 * @param flt 卷积核存放的首地址
 * @param fm_w 原始特征信号长度
 * @param fm_f 卷积核长度
 * @param fm_s 卷积步长
 * @return double* 卷积后的新特征数组首地址
 */
double* conv(double* fs, double* flt, int fm_w, int fm_f, int fm_s) {
    // 计算卷积后新特征的长度（整数除法取整）
    int new_len = (fm_w - fm_f) / fm_s + 1;
    double* result = new double[new_len]();

    // 卷积核心计算：滑动卷积核求点积和
    for (int i = 0; i < new_len; i++) {
        int start = i * fm_s;
        double sum = 0.0;
        for (int j = 0; j < fm_f; j++) {
            sum += fs[start + j] * flt[j];
        }
        result[i] = sum;
    }
    return result;
}

// 信号异常检测函数（严格匹配题目示例的检测逻辑）
void detectSignal() {
    // 题目指定的特征信号
    double signal[] = { 1,1,12,14,12,10,6,20,7,5,3,2,1,1,10,14,13,12,12,12,9,7,17,1,1,1,0 };
    int sig_len = sizeof(signal) / sizeof(double);

    // 设计卷积核：上升检测核[1, -1]，毛刺检测核[1, -2, 1]
    double rise_kernel[] = { 1, -1 };
    double burr_kernel[] = { 1, -2, 1 };
    int rise_len = sizeof(rise_kernel) / sizeof(double);
    int burr_len = sizeof(burr_kernel) / sizeof(double);
    int step = 1;

    // 卷积计算
    double* rise_conv = conv(signal, rise_kernel, sig_len, rise_len, step);
    double* burr_conv = conv(signal, burr_kernel, sig_len, burr_len, step);

    
    cout << "特征信号：" << endl;
    for (int i = 0; i < sig_len; i++) {
        cout << setw(3) << signal[i];
        if ((i + 1) % 8 == 0) cout << endl; // 每8个数据换行，匹配题目格式
    }
    cout << endl << endl;

    
    const double rise_thresh = 10.0;  // 上升阈值
    const double burr_thresh = 30.0;  // 毛刺阈值

    // 检测上升信号
    for (int i = 0; i < (sig_len - rise_len) / step + 1; i++) {
        if (rise_conv[i] >= rise_thresh) {
            cout << "在 " << i << " 位置，检测到【上升】信号" << endl;
        }
    }

    // 检测毛刺信号
    for (int i = 0; i < (sig_len - burr_len) / step + 1; i++) {
        if (abs(burr_conv[i]) >= burr_thresh) {
            cout << "在 " << i << " 位置，检测到【毛刺】信号" << endl;
        }
    }

    // 释放内存
    delete[] rise_conv;
    delete[] burr_conv;
}

int main() {
   
    cout << "卷积操作测试（题目示例数据)" << endl;
    // a) 卷积核filter：[-2.5, 0, 1, 1.5]
    double filter[] = { -2.5, 0, 1, 1.5 };
    int f_len = sizeof(filter) / sizeof(double);

    // b) 原始特征信号（题目示例的固定数据，长度20）
    double featuresig[] = { 2,6,8,2,15,8,1,2,10,12,5,16,19,3,19,8,3,5,17,6 };
    int w = sizeof(featuresig) / sizeof(double);

    // c) 滑动步长为2
    int step = 2;

    // d) 调用卷积函数
    double* conv_result = conv(featuresig, filter, w, f_len, step);
    int conv_len = (w - f_len) / step + 1;

    // e) 按题目格式输出结果
    cout << "卷积核：";
    for (int i = 0; i < f_len; i++) {
        cout << filter[i] << " ";
    }
    cout << endl << endl;

    cout << "特征信号：" << endl;
    for (int i = 0; i < w; i++) {
        cout << setw(3) << featuresig[i];
        if ((i + 1) % 10 == 0) cout << endl;
    }
    cout << endl << endl;

    cout << "卷积后的特征值：" << endl;
    for (int i = 0; i < conv_len; i++) {
        cout << setw(5) << conv_result[i];
    }
    cout << endl << endl;

   
    cout << "信号异常检测（题目示例数据）" << endl;
    detectSignal();

    // 释放内存
    delete[] conv_result;
    conv_result = nullptr;

    return 0;
}