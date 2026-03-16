#include<iostream>
#include<cmath>
#include<iomanip>
using namespace std;
/**
* @brief      采用rand函数，产生[a,b]间的随机实数
* @param a    随机数区间下限
* @param b    随机数区间上限
* @return     生成的随机数**/
double rnd(double a, double b) { return a + rand() * 1.0 / RAND_MAX * (b - a); }
const int N = 100;   // 信号长度
void CreateData(double s[], double final[]) {
    double raw[N + 4];          // 方便n=0的计算
    for (int i = 0; i < 5; ++i) {
        raw[i] = rnd(-1.0, 1.0);
    }
    for (int i = 5; i < N + 4; ++i) {
        raw[i] = sin(i / 50.0) + rnd(-1.0, 1.0);
    }
    cout << "滤波：" << '\n';
    for (int i = 0; i < N; ++i) {
        s[i] = raw[i + 4]; // 算信号序列
        final[i] = (raw[i] + raw[i + 1] + raw[i + 2] + raw[i + 3] + raw[i + 4]) / 5.0;
        cout << final[i] << '\t' <<setw(4);
    }//算滤波
    cout << '\n';
}
double Mean(double s[]) {
    double sum = 0.0;
    for (int i = 0; i < N; ++i) sum += s[i];
    return sum / N;
}//算均值
double Variance(double s[],double final[]) {
    double sum = 0.0;
    for (int i = 0; i < N; ++i) {
        sum += (final[i] - s[i]) * (final[i] - s[i]);
    }
    return sum / (N - 1);   // 算方差
}
double StdDeviation(double s[], double final[]) {
    return sqrt(Variance(s,final));//算标准差
}
/*  测试  */
int main() {
    srand((unsigned)time(nullptr));
    double s[N], final[N];
    CreateData(s, final);
    cout << "信号均值   : " << Mean(s) << '\n';
    cout << "信号方差   : " << Variance(s,final) << '\n';
    cout << "信号标准差 : " << StdDeviation(s,final) << '\n';
    return 0;
}
//代码中还需要包含注释，内容包括函数参数和返回值

