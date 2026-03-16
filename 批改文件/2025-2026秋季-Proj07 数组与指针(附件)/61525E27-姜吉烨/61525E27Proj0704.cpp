#include<iostream>
#include<cmath>
#include<cstdlib>
#include<iomanip>

using namespace std;

double* conv(double* fs, double* flt, int fm_w, int fm_f, int fm_s) {
	int wl = (fm_w - fm_f) / fm_s + 1;
	double* result = new double[wl];
    for (int i = 0; i < wl; ++i) {
        double sum = 0.0;
        int j = i * fm_s;
            for (int k = 0; k < fm_f; k++) {
                sum = sum+fs[j + k] * flt[k];
            }
        result[i] = sum;
    }
    return result;
}

void print(double* a, int length,const char* lable) {
    cout << lable << endl;
    for (int i = 0; i < length; i++) {
        cout << setw(7) << a[i];
        if ((i+1) % 10 == 0) {
            cout << endl;
        }
    }
    cout << endl;
}
void detectAnomalies(double* signal, int len) {
    print(signal, len, "特征信号");
    // 上升检测滤波器 [-1, 1]
    double up_filter[] = { -1, 1 };
    int up_f = 2;
    int up_len = len - up_f + 1;
    double* up_result = conv((double*)signal, up_filter, len, up_f, 1);

    // 毛刺检测滤波器 [-1, 2, -1]
    double spike_filter[] = { -1, 2, -1 };
    int spike_f = 3;
    int spike_len = len - spike_f + 1;
    double* spike_result = conv((double*)signal, spike_filter, len, spike_f, 1);

    // 设置阈值
    const double THRESHOLD_UP = 5.0;     // 上升响应大于此值
    const double THRESHOLD_SPIKE = 8.0;  // 毛刺响应绝对值大于此值

    // 判断上升
    for (int i = 0; i < up_len; ++i) {
        if (up_result[i] > THRESHOLD_UP) {
            cout << "在 " << i << " 位置，检测到 [上升] 信号" << endl;
        }
    }

    // 判断毛刺
    for (int i = 0; i < spike_len; ++i) {
        if (abs(spike_result[i]) > THRESHOLD_SPIKE) {
            cout << "在 " << i << " 位置，检测到 [毛刺] 信号" << endl;
        }
    }

    // 释放内存
    delete[] up_result;
    delete[] spike_result;
}
int main() {
    double filter[] = { -2.5,0,1,1.5 };
    int fm_f = 4;          // 滤波器长度
    int fm_w = 20;         // 原始信号长度
    int fm_s = 2;          // 步长
    //srand(static_cast <unsigned> (time(0)));
    double* fs = new double[fm_w];
    for (int i = 0; i < fm_w; i++) {
        fs[i] = rand() % 20 + 1;
    }
    double* result = conv(fs, filter, fm_w, fm_f, fm_s);
    int wl = (fm_w - fm_f) / fm_s + 1;
    print(filter, fm_f, "卷积核");
    print(fs,fm_w, "特征信号");
    print(result, wl, "卷积后的特征值");
    delete[] fs;
    delete[] result;

    cout << "====================================="<<endl;

    double signal[] = { 1, 1, 12, 14, 12, 10, 6, 20, 7, 5,
                    3, 2, 1, 1, 10, 14, 13, 12, 12, 12,
                    9, 7, 17, 1, 1, 1, 0 };
    int len = 27;

    detectAnomalies(signal, len);

    return 0;
}
